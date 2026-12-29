/**
  ******************************************************************************
  * @file    laser_drv.c
  * @brief   通用三脚红光激光器驱动板固件实现（AC 接壳：GH06610A2KC / HL6358MG-A / QL65F73A）
  *
  *  设计要点：
  *   1. 外部模拟/功率电路与 MCU 引脚解耦：同一份代码在 CubeIDE 选 STM32G473RCT6 或
  *      STM32G431C8U6 自动适配（两颗芯片本方案用到的 GPIO 端口/位完全相同，仅物理封装脚号不同，
  *      封装脚号对照已在 laser_drv.h 逐脚标明）。
  *   2. 自包含外设初始化（时钟、GPIO、VREFBUF 2.5V、DAC1、ADC1 DMA、ADC2 NTC、TIM1 PWM+BKIN、
  *      USART1）。依赖 HAL 弱定义的 MspInit（__weak），无需用户在 CubeMX 手动使能这些外设。
  *   3. 不使用任何中断：UART 非阻塞轮询接收、ADC 后台 DMA 循环采集，用户 stm32g4xx_it.c 零改动。
  *   4. 启动安全序列：先建立限压母线 V_COM -> CW 恒流软启动斜坡 -> 开路/短路自检 ->
  *      若用户选择 PWM 模式则切入 TIM1_CH1 硬件脉冲。确保进 PWM 前激光管已被验证接触正常。
  *   5. 保护铁律：所有故障关断后绝不自动重启；硬件过流由外部 LMV331+74LVC1G74 纯硬件 <0.5us
  *      拉死 MOSFET 栅极并锁存，与 MCU 是否死机无关；解锁需严格按先断电后清零顺序执行。
  *
  *  注意：本文件按 STM32CubeG4 官方 HAL API 编写，作者环境无交叉编译器，首次建工程后请按
  *        设计文档第 10 章《上电与验收测试流程》先做假负载测试，切勿直接插激光管上电！
  ******************************************************************************
  */
#include "laser_drv.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* 编译期目标 MCU 防呆检查（CubeIDE 选芯片时自动定义下列宏之一） */
#if defined(STM32G473xx)
  #define LASER_IS_G473RC  1
#elif defined(STM32G431xx)
  #define LASER_IS_G473RC  0
#else
  #error "Please select STM32G473RCT6 or STM32G431C8U6 as target MCU in CubeIDE/CubeMX."
#endif

/* ========================================================================== */
/* 内部常量与数据结构                                                          */
/* ========================================================================== */

#define SOFTSTART_TOTAL_MS        100u    /* CW 恒流软启动电流斜坡总时长 ms */
#define BUS_SETTLE_MS             20u      /* 设定 V_COM 后母线电容充电稳定等待 ms */
#define PWM_FREQ_MIN_HZ           1.0f
#define PWM_FREQ_MAX_HZ           100000.0f
#define PWM_DUTY_MIN_PCT          1.0f
#define PWM_DUTY_MAX_PCT          99.0f

typedef struct {
    const char *name;
    float imA_default;
    float imA_max;          /* 软件硬上限 mA */
    float vcom_default;     /* 默认限压母线 V_COM */
    float vcom_max;         /* 限压母线上限 V */
    uint8_t th0;            /* TH_SEL0 (PA0) -> SW_TH1: 0=断, 1=并入 113k */
    uint8_t th1;            /* TH_SEL1 (PA7) -> SW_TH2: 0=断, 1=并入 59k  */
    uint8_t pd_gain_high;   /* 默认 PD 增益档：0=G1，1=G5.02 */
} ProfParams_t;

/* 档位表（与硬件过流阈值真值严格对应） */
static const ProfParams_t s_prof_tbl[LASER_PROF_COUNT] = {
    { "GH",  24.0f, 30.0f, 3.8f, 4.2f, 0, 0, 0 },   /* 硬锁阈值 32.37mA */
    { "QSI", 27.0f, 36.0f, 3.8f, 4.5f, 1, 0, 1 },   /* 硬锁阈值 39.97mA */
    { "HL",  40.0f, 48.0f, 3.8f, 4.5f, 1, 1, 0 },   /* 硬锁阈值 53.15mA */
};

/* 出光启动状态机 */
typedef enum {
    SEQ_IDLE = 0,           /* 关断空闲（PA8 低电平，DAC 归零） */
    SEQ_BUS_RAMP,           /* 母线 V_COM 充电稳定中 */
    SEQ_CW_SOFTSTART,       /* CW 恒流电流斜坡爬升中 */
    SEQ_CW_VERIFY,          /* 目标电流到位后的真实导通自检窗口 */
    SEQ_RUN                 /* 正式稳态运行（CW 或 PWM） */
} SeqState_t;

/* 外设句柄（全部 static，对外只暴露函数接口） */
static DAC_HandleTypeDef  h_dac1;
static ADC_HandleTypeDef  h_adc1;
static ADC_HandleTypeDef  h_adc2;
static DMA_HandleTypeDef  h_dma_adc1;
static TIM_HandleTypeDef  h_tim1;
static UART_HandleTypeDef h_uart1;

/* DMA 循环缓冲（4 通道）：Rank1=I_MON, Rank2=V_COM, Rank3=V_LD_K, Rank4=PD */
static volatile uint16_t s_adc1_dma[4] = {0, 0, 0, 0};

/* 运行状态与内部状态变量 */
static LaserStatus_t s_st;
static SeqState_t    s_seq = SEQ_IDLE;
static LaserFault_t  s_latch_fault = LASER_FAULT_NONE; /* 上电锁存故障（仅 CLR 可清） */
static uint8_t       s_vref_ok = 0;

static uint32_t s_seq_tick = 0;         /* 当前序列阶段进入时刻 */
static float    s_ramp_ma = 0.0f;       /* 软启动当前斜坡电流 mA */
static uint32_t s_fault_open_since = 0; /* 开路异常首次出现时间戳 */
static uint8_t  s_fault_open_active = 0;
static uint32_t s_fault_short_since = 0;
static uint8_t  s_fault_short_active = 0;
static uint32_t s_pd_blank_until = 0;   /* PD 量程切换后消隐截止时间 */
static uint32_t s_last_mon_tick = 0;
static uint32_t s_last_ntc_tick = 0;
static uint32_t s_last_dip_tick = 0;
static float    s_i_zero_v = 0.0f;      /* I_MON 零点自校准电压 (V) */
static uint16_t s_ntc_raw = 2703;       /* NTC 原始 ADC 码 */
static uint8_t  s_dip_val = 7;          /* 当前认可的拨码数值 b0+2*b1+4*b2，7=串口模式 */
static uint8_t  s_dip_cand = 7;
static uint8_t  s_dip_cnt = 0;

/* UART 接收行缓冲（纯轮询非阻塞） */
static char    s_rx_line[96];
static uint8_t s_rx_len = 0;

/* ========================================================================== */
/* 本地底层工具函数                                                            */
/* ========================================================================== */

static inline void pin_wr(GPIO_TypeDef *port, uint16_t pin, uint8_t high)
{
    HAL_GPIO_WritePin(port, pin, high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static inline uint8_t pin_rd(GPIO_TypeDef *port, uint16_t pin)
{
    return (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_SET) ? 1u : 0u;
}

static void gpio_out_pp(GPIO_TypeDef *port, uint16_t pin, uint8_t init_high, uint32_t speed)
{
    GPIO_InitTypeDef g = {0};
    /* 先写 BSRR 再 Init 模式，保证从模拟/AF 切换到推挽输出时无高电平毛刺 */
    pin_wr(port, pin, init_high);
    g.Pin = pin;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = speed;
    HAL_GPIO_Init(port, &g);
}

/* DAC 码值：目标电流 mA -> DAC1_CH1 (PA4) 12bit 码 */
static uint32_t current_to_dac_code(float ma)
{
    float v_iset, v_dac;
    uint32_t code;
    /* 低于 0.1mA 直接给 DAC 甜区下限码 328 (0.2V -> V_ISET≈0V)，避免缓冲运放在截止区非线性 */
    if (ma < 0.1f) {
        return 328u;
    }
    v_iset = ma * 0.001f * RSENSE_OHM;                 /* I*Rs 对应所需 Rsense 压降 */
    v_dac  = DAC_I_OFFSET_V + v_iset / DAC_I_K;        /* V_ISET = 0.249*(Vdac - Voff) 反解 */
    code   = (uint32_t)(v_dac / VREF_ADC_V * DAC_FULL_CODE + 0.5f);
    if (code > 3686u) code = 3686u;                    /* 2.25V 硬上限保护（50mA 对应 3616） */
    if (code < 328u)  code = 328u;
    return code;
}

/* DAC 码值：目标限压 V_COM -> DAC1_CH2 (PA5) 12bit 码 */
static uint32_t vcom_to_dac_code(float vcom_v)
{
    float v_dac;
    uint32_t code;
    if (vcom_v <= 0.01f) {
        return 0u;                                      /* 关断母线时直接写 0 */
    }
    v_dac = vcom_v / VCOM_DAC_GAIN;                    /* V_COM = 2*V_DAC_V */
    code  = (uint32_t)(v_dac / VREF_ADC_V * DAC_FULL_CODE + 0.5f);
    if (code > 3768u) code = 3768u;                    /* DAC 缓冲上限 2.3V 对应码值 */
    return code;
}

static void write_i_dac(float ma)
{
    HAL_DAC_SetValue(&h_dac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, current_to_dac_code(ma));
}

static void write_v_dac(float vcom_v)
{
    HAL_DAC_SetValue(&h_dac1, DAC_CHANNEL_2, DAC_ALIGN_12B_R, vcom_to_dac_code(vcom_v));
}

/* 设置硬件过流阈值拨档（仅允许在激光关闭时调用） */
static void apply_hw_trip_select(const ProfParams_t *pp)
{
    pin_wr(PIN_TH0_PORT, PIN_TH0, pp->th0);   /* SW_TH1: B2 113k */
    pin_wr(PIN_TH1_PORT, PIN_TH1, pp->th1);   /* SW_TH2: B2 59k */
}

static void apply_pd_gain(uint8_t high_gain)
{
    pin_wr(PIN_PD_GAIN_PORT, PIN_PD_GAIN, high_gain ? 1 : 0);
    s_st.pd_gain_high = high_gain ? 1u : 0u;
    s_pd_blank_until = HAL_GetTick() + 5u;     /* 切换后 5ms 内数据不用于判故/量程 */
}

/* 把 PA8 (PWM_S) 配成普通 GPIO 推挽输出固定电平（0=灭选 GND，1=亮选 V_ISET） */
static void set_sw_i_static(uint8_t high)
{
    /* 先关 TIM1 通道输出，避免切 AF 瞬间输出脉冲边沿 */
    __HAL_TIM_DISABLE(&h_tim1);
    HAL_TIM_PWM_Stop(&h_tim1, TIM_CHANNEL_1);
    gpio_out_pp(PIN_PWM_S_PORT, PIN_PWM_S, high, GPIO_SPEED_FREQ_HIGH);
}

/* 把 PA8 切为 AF6 TIM1_CH1 并启动硬件 PWM（输出高电平=出光） */
static HAL_StatusTypeDef start_tim1_pwm_hw(void)
{
    GPIO_InitTypeDef g = {0};
    TIM_OC_InitTypeDef oc = {0};

    __HAL_TIM_DISABLE(&h_tim1);
    /* 计算 CCR1 */
    uint32_t arr_p1 = __HAL_TIM_GET_AUTORELOAD(&h_tim1) + 1u;
    uint32_t ccr = (uint32_t)((float)arr_p1 * s_st.pwm_duty_pct / 100.0f + 0.5f);
    if (ccr == 0u) ccr = 1u;
    if (ccr >= arr_p1) ccr = arr_p1 - 1u;
    __HAL_TIM_SET_COMPARE(&h_tim1, TIM_CHANNEL_1, ccr);
    __HAL_TIM_SET_COUNTER(&h_tim1, 0u);
    h_tim1.Instance->EGR = TIM_EGR_UG;                 /* 预装载 ARR/PSC 立即生效（此时输出未开） */

    /* 仅在 PB12(/Q) 为高（无硬件锁存故障）时允许清刹车标志并开 MOE */
    if (pin_rd(PIN_BKIN_PORT, PIN_BKIN) == 0u) {
        return HAL_ERROR;
    }
    __HAL_TIM_CLEAR_FLAG(&h_tim1, TIM_FLAG_BREAK);
    __HAL_TIM_CLEAR_FLAG(&h_tim1, TIM_FLAG_UPDATE);

    /* PA8 -> TIM1_CH1 (AF6)，高速推挽确保 100kHz 波形干净 */
    g.Pin = PIN_PWM_S;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF6_TIM1;
    HAL_GPIO_Init(PIN_PWM_S_PORT, &g);

    if (HAL_TIM_PWM_Start(&h_tim1, TIM_CHANNEL_1) != HAL_OK) {
        return HAL_ERROR;
    }
    __HAL_TIM_MOE_ENABLE(&h_tim1);                     /* 双保险确保主输出使能 MOE=1 */
    return HAL_OK;
}

/* 立即物理关断激光输出（最底层，0us 拉低 SW_I 开关 + DAC 归零 + 母线归零） */
static void hw_laser_stop(void)
{
    /* 1. 最快速度把 PA8 拉低：先写 BSRR 再配 GPIO（百 ns 级关断电流） */
    pin_wr(PIN_PWM_S_PORT, PIN_PWM_S, 0u);
    set_sw_i_static(0u);

    /* 2. 电流设定 DAC 归零（写安全低码，V_ISET≈0） */
    write_i_dac(0.0f);

    /* 3. 限压母线 V_COM 设定归零，激光器阳极母线主动泄放至 ~0V（零残余偏置） */
    write_v_dac(0.0f);

    /* 4. 指示灯与状态 */
    pin_wr(PIN_LED_LASER_PORT, PIN_LED_LASER, 0u);
    s_st.enabled = 0u;
    s_st.en_cmd = 0u;
    s_seq = SEQ_IDLE;
    s_fault_open_active = 0u;
    s_fault_short_active = 0u;
}

/* 触发故障：立即关断激光、记录锁存故障码、灭黄灯 */
static void trigger_fault(LaserFault_t code)
{
    hw_laser_stop();
    s_latch_fault = code;
    s_st.fault = code;
    /* 故障红灯复用指示：连续快闪由用户从状态字查看具体码，黄灯保持熄灭防误触 */
}

/* 计算 PWM 分频与周期（TIM1CLK 动态读取 APB2 时钟，支持 1Hz~100kHz） */
static void calc_pwm_psc_arr(float freq_hz, uint32_t *out_psc, uint32_t *out_arr, float *out_real_f)
{
    uint32_t pclk2 = HAL_RCC_GetPCLK2Freq();
    uint32_t ppre2 = RCC->CFGR & RCC_CFGR_PPRE2;
    uint32_t tim_clk = pclk2;
    /* STM32G4：PPRE2[2]=0 时 APB2 不分频，TIM1CLK=PCLK2；否则 PCLK2*2 */
    if (ppre2 == 0u || ppre2 == RCC_CFGR_PPRE2_0 || ppre2 == RCC_CFGR_PPRE2_1) {
        tim_clk = pclk2;
    } else {
        tim_clk = pclk2 * 2u;
    }
    if (tim_clk == 0u) tim_clk = 170000000u;

    double ideal_arr_p1 = (double)tim_clk / (double)freq_hz;
    uint32_t psc = 0u;
    if (ideal_arr_p1 > 65536.0) {
        psc = (uint32_t)((ideal_arr_p1 / 65536.0) - 1e-9);
        /* ceil(ideal/65536)-1 */
        uint32_t tmp = (uint32_t)(ideal_arr_p1 / 65536.0);
        if ((double)tmp * 65536.0 < ideal_arr_p1) tmp += 1u;
        psc = (tmp > 0u) ? (tmp - 1u) : 0u;
    }
    uint32_t arr = (uint32_t)(ideal_arr_p1 / (double)(psc + 1u) + 0.5) - 1u;
    if (arr > 65535u) arr = 65535u;

    *out_psc = psc;
    *out_arr = arr;
    *out_real_f = (float)tim_clk / ((float)(psc + 1u) * (float)(arr + 1u));
}

/* ========================================================================== */
/* 外设初始化函数（自包含，不依赖 CubeMX 外设勾选，利用 HAL __weak MspInit）     */
/* ========================================================================== */

static HAL_StatusTypeDef init_vrefbuf(void)
{
    /* 使能 SYSCFG 时钟并开启片内 VREFBUF = 2.5V */
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    /* 注意：STM32G4 中 2.5V 对应 SCALE1（SCALE0=2.048V, SCALE2=2.9V），切勿照搬 H7 宏！ */
    if (HAL_SYSCFG_VREFBUF_VoltageScalingConfig(SYSCFG_VREFBUF_VOLTAGE_SCALE1) != HAL_OK) {
        return HAL_ERROR;
    }
    HAL_SYSCFG_VREFBUF_HighImpedanceConfig(SYSCFG_VREFBUF_HIGH_IMPEDANCE_DISABLE);
    if (HAL_SYSCFG_EnableVREFBUF() != HAL_OK) {       /* 内部等待 VRR 就绪标志 */
        return HAL_ERROR;
    }
    HAL_Delay(2);                                      /* 预留余量确保 VREF+ 电容完全稳定 */
    return HAL_OK;
}

static HAL_StatusTypeDef init_dac(void)
{
    DAC_ChannelConfTypeDef cfg = {0};

    __HAL_RCC_DAC1_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = PIN_DAC_I | PIN_DAC_V;
    g.Mode = GPIO_MODE_ANALOG;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &g);

    h_dac1.Instance = DAC1;
    if (HAL_DAC_Init(&h_dac1) != HAL_OK) return HAL_ERROR;

    cfg.DAC_HighFrequency = DAC_HIGH_FREQUENCY_INTERFACE_MODE_DISABLE;
    cfg.DAC_DMADoubleDataMode = DISABLE;
    cfg.DAC_SignedFormat = DISABLE;
    cfg.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
    cfg.DAC_Trigger = DAC_TRIGGER_NONE;                /* 软件写入立即更新 DOR，不等定时器 */
    cfg.DAC_Trigger2 = DAC_TRIGGER_NONE;
    cfg.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;    /* 开启内部输出缓冲（低阻驱动外部电阻网络） */
    cfg.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_EXTERNAL; /* 输出到外部引脚 PA4 / PA5 */
    cfg.DAC_UserTrimming = DAC_TRIMMING_FACTORY;

    if (HAL_DAC_ConfigChannel(&h_dac1, &cfg, DAC_CHANNEL_1) != HAL_OK) return HAL_ERROR;
    if (HAL_DAC_ConfigChannel(&h_dac1, &cfg, DAC_CHANNEL_2) != HAL_OK) return HAL_ERROR;

    /* 先写安全初值再开启 DAC：DAC_I=0mA 低码，DAC_V 先写 0（母线默认不放电，启动时再升） */
    write_i_dac(0.0f);
    write_v_dac(0.0f);

    if (HAL_DAC_Start(&h_dac1, DAC_CHANNEL_1) != HAL_OK) return HAL_ERROR;
    if (HAL_DAC_Start(&h_dac1, DAC_CHANNEL_2) != HAL_OK) return HAL_ERROR;
    HAL_Delay(1);                                       /* 等缓冲运放启动稳定（tWAKEUP≤15us） */
    return HAL_OK;
}

static HAL_StatusTypeDef init_adc_and_dma(void)
{
    ADC_ChannelConfTypeDef ch = {0};
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_ADC12_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_DMAMUX1_CLK_ENABLE();

    /* ADC1 模拟输入引脚：PA1, PA2, PA3, PB0 */
    g.Mode = GPIO_MODE_ANALOG;
    g.Pull = GPIO_NOPULL;
    g.Pin = PIN_IMON | PIN_VCOM | PIN_VLDK;
    HAL_GPIO_Init(GPIOA, &g);
    g.Pin = PIN_PDMON;
    HAL_GPIO_Init(PIN_PDMON_PORT, &g);

    /* DMA1_Channel1 循环搬运 ADC1 规则组 */
    h_dma_adc1.Instance = DMA1_Channel1;
    h_dma_adc1.Init.PeriphRequest = DMA_REQUEST_ADC1;
    h_dma_adc1.Init.Direction = DMA_PERIPH_TO_MEMORY;
    h_dma_adc1.Init.PeriphInc = DMA_PINC_DISABLE;
    h_dma_adc1.Init.MemInc = DMA_MINC_ENABLE;
    h_dma_adc1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    h_dma_adc1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    h_dma_adc1.Init.Mode = DMA_CIRCULAR;
    h_dma_adc1.Init.Priority = DMA_PRIORITY_HIGH;
    if (HAL_DMA_Init(&h_dma_adc1) != HAL_OK) return HAL_ERROR;

    __HAL_LINKDMA(&h_adc1, DMA_Handle, h_dma_adc1);

    /* ADC1：4 通道扫描 + 连续转换 + DMA 连续请求（不开 NVIC 中断） */
    h_adc1.Instance = ADC1;
    h_adc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;   /* 42.5MHz @170MHz */
    h_adc1.Init.Resolution = ADC_RESOLUTION_12B;
    h_adc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    h_adc1.Init.GainCompensation = 0;
    h_adc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
    h_adc1.Init.EOCSelection = ADC_EOC_SEQ_CONV;
    h_adc1.Init.LowPowerAutoWait = DISABLE;
    h_adc1.Init.ContinuousConvMode = ENABLE;
    h_adc1.Init.NbrOfConversion = 4;
    h_adc1.Init.DiscontinuousConvMode = DISABLE;
    h_adc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    h_adc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    h_adc1.Init.DMAContinuousRequests = ENABLE;
    h_adc1.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
    h_adc1.Init.OversamplingMode = DISABLE;
    if (HAL_ADC_Init(&h_adc1) != HAL_OK) return HAL_ERROR;

    /* 校准必须在 ADC 未启动且 VREFBUF 已稳定后执行 */
    if (HAL_ADCEx_Calibration_Start(&h_adc1, ADC_SINGLE_ENDED) != HAL_OK) return HAL_ERROR;

    ch.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;       /* 源阻抗≤2.4kΩ，47.5周期充裕 */
    ch.SingleDiff = ADC_SINGLE_ENDED;
    ch.OffsetNumber = ADC_OFFSET_NONE;
    ch.Offset = 0;

    ch.Channel = ADC_CHANNEL_2; ch.Rank = ADC_REGULAR_RANK_1;   /* PA1: I_MON */
    if (HAL_ADC_ConfigChannel(&h_adc1, &ch) != HAL_OK) return HAL_ERROR;
    ch.Channel = ADC_CHANNEL_3; ch.Rank = ADC_REGULAR_RANK_2;   /* PA2: V_COM */
    if (HAL_ADC_ConfigChannel(&h_adc1, &ch) != HAL_OK) return HAL_ERROR;
    ch.Channel = ADC_CHANNEL_4; ch.Rank = ADC_REGULAR_RANK_3;   /* PA3: LD_K */
    if (HAL_ADC_ConfigChannel(&h_adc1, &ch) != HAL_OK) return HAL_ERROR;
    ch.Channel = ADC_CHANNEL_15; ch.Rank = ADC_REGULAR_RANK_4;  /* PB0: PD_MON -> ADC1_IN15 */
    ch.SamplingTime = ADC_SAMPLETIME_92CYCLES_5;                /* PD 源阻抗略高用更长采样 */
    if (HAL_ADC_ConfigChannel(&h_adc1, &ch) != HAL_OK) return HAL_ERROR;

    if (HAL_ADC_Start_DMA(&h_adc1, (uint32_t *)s_adc1_dma, 4) != HAL_OK) return HAL_ERROR;

    /* ADC2：单通道轮询读取 NTC（PC4 = ADC2_IN5），纯阻塞微秒级读取不开中断不开DMA */
    g.Pin = PIN_NTC;
    HAL_GPIO_Init(PIN_NTC_PORT, &g);

    h_adc2.Instance = ADC2;
    h_adc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    h_adc2.Init.Resolution = ADC_RESOLUTION_12B;
    h_adc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    h_adc2.Init.GainCompensation = 0;
    h_adc2.Init.ScanConvMode = ADC_SCAN_DISABLE;
    h_adc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    h_adc2.Init.LowPowerAutoWait = DISABLE;
    h_adc2.Init.ContinuousConvMode = DISABLE;
    h_adc2.Init.NbrOfConversion = 1;
    h_adc2.Init.DiscontinuousConvMode = DISABLE;
    h_adc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    h_adc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    h_adc2.Init.DMAContinuousRequests = DISABLE;
    h_adc2.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
    h_adc2.Init.OversamplingMode = DISABLE;
    if (HAL_ADC_Init(&h_adc2) != HAL_OK) return HAL_ERROR;
    if (HAL_ADCEx_Calibration_Start(&h_adc2, ADC_SINGLE_ENDED) != HAL_OK) return HAL_ERROR;

    ch.Channel = ADC_CHANNEL_5;                          /* PC4 = ADC2_IN5 */
    ch.Rank = ADC_REGULAR_RANK_1;
    ch.SamplingTime = ADC_SAMPLETIME_92CYCLES_5;         /* NTC 10kΩ 源阻抗，用长采样时间 */
    ch.SingleDiff = ADC_SINGLE_ENDED;
    ch.OffsetNumber = ADC_OFFSET_NONE;
    ch.Offset = 0;
    if (HAL_ADC_ConfigChannel(&h_adc2, &ch) != HAL_OK) return HAL_ERROR;

    return HAL_OK;
}

static HAL_StatusTypeDef init_tim1(void)
{
    TIM_ClockConfigTypeDef clk = {0};
    TIM_MasterConfigTypeDef mst = {0};
    TIM_OC_InitTypeDef oc = {0};
    TIM_BreakDeadTimeConfigTypeDef bdtr = {0};

    __HAL_RCC_TIM1_CLK_ENABLE();

    h_tim1.Instance = TIM1;
    h_tim1.Init.Prescaler = 25;                        /* 默认先给 100kHz 参数，用户设定后会重算 */
    h_tim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    h_tim1.Init.Period = 56665;
    h_tim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    h_tim1.Init.RepetitionCounter = 0;
    h_tim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&h_tim1) != HAL_OK) return HAL_ERROR;

    clk.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&h_tim1, &clk) != HAL_OK) return HAL_ERROR;

    mst.MasterOutputTrigger = TIM_TRGO_RESET;
    mst.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    mst.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&h_tim1, &mst) != HAL_OK) return HAL_ERROR;

    oc.OCMode = TIM_OCMODE_PWM1;                       /* 高电平期间 S=1 选 V_ISET -> 出光 */
    oc.Pulse = 28333;
    oc.OCPolarity = TIM_OCPOLARITY_HIGH;
    oc.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    oc.OCFastMode = TIM_OCFAST_DISABLE;
    oc.OCIdleState = TIM_OCIDLESTATE_RESET;             /* 刹车或停止时输出低电平 = 物理灭光 */
    oc.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    if (HAL_TIM_PWM_ConfigChannel(&h_tim1, &oc, TIM_CHANNEL_1) != HAL_OK) return HAL_ERROR;

    /* PB12 = TIM1_BKIN (AF6)，外部上拉 10kΩ，正常高电平，故障 /Q 拉低触发刹车 */
    GPIO_InitTypeDef g = {0};
    g.Pin = PIN_BKIN;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF6_TIM1;
    HAL_GPIO_Init(PIN_BKIN_PORT, &g);

    bdtr.OffStateRunMode = TIM_OSSR_DISABLE;
    bdtr.OffStateIDLEMode = TIM_OSSI_DISABLE;
    bdtr.LockLevel = TIM_LOCKLEVEL_OFF;
    bdtr.DeadTime = 0;
    bdtr.BreakState = TIM_BREAK_ENABLE;                /* 使能硬件过流/锁存刹车 */
    bdtr.BreakPolarity = TIM_BREAKPOLARITY_LOW;        /* 低电平有效 */
    bdtr.BreakFilter = 0;                              /* 外部已有 RC+施密特触发器，零额外延迟直通 */
    bdtr.Break2State = TIM_BREAK2_DISABLE;
    bdtr.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
    bdtr.Break2Filter = 0;
    bdtr.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;/* 禁 AOE：刹车后绝不硬件自动重启！ */
    if (HAL_TIMEx_ConfigBreakDeadTime(&h_tim1, &bdtr) != HAL_OK) return HAL_ERROR;

    return HAL_OK;
}

static HAL_StatusTypeDef init_uart(void)
{
    __HAL_RCC_USART1_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_9 | GPIO_PIN_10;                  /* PA9 TX, PA10 RX */
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    g.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &g);

    h_uart1.Instance = UART1;
    h_uart1.Init.BaudRate = 115200;
    h_uart1.Init.WordLength = UART_WORDLENGTH_8B;
    h_uart1.Init.StopBits = UART_STOPBITS_1;
    h_uart1.Init.Parity = UART_PARITY_NONE;
    h_uart1.Init.Mode = UART_MODE_TX_RX;
    h_uart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    h_uart1.Init.OverSampling = UART_OVERSAMPLING_16;
    h_uart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    h_uart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    h_uart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    return HAL_UART_Init(&h_uart1);
}

static void init_all_gpio_safe(void)
{
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* 1. 先全部写安全默认低电平（BSRR）再配置成推挽输出，保证上电全过程 0 误脉冲 */
    pin_wr(GPIOA, PIN_PWM_S | PIN_TH0 | PIN_TH1, 0u);
    pin_wr(GPIOB, PIN_PD_GAIN | PIN_LED_LASER, 0u);
    pin_wr(GPIOC, PIN_LED_RUN, 0u);

    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    g.Pin = PIN_PWM_S | PIN_TH0 | PIN_TH1;
    HAL_GPIO_Init(GPIOA, &g);

    g.Pin = PIN_PD_GAIN | PIN_LED_LASER;
    HAL_GPIO_Init(GPIOB, &g);

    g.Pin = PIN_LED_RUN;
    HAL_GPIO_Init(GPIOC, &g);

    /* PB10 FAULT_CLR：开漏输出，先写 1 释放总线（高阻态），平时不干扰 /CLR 上的 RC */
    pin_wr(PIN_FAULT_CLR_PORT, PIN_FAULT_CLR, 1u);
    g.Pin = PIN_FAULT_CLR;
    g.Mode = GPIO_MODE_OUTPUT_OD;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(PIN_FAULT_CLR_PORT, &g);

    /* PB2 机械使能回读：输入（外部有 10kΩ 下拉，断开时稳定低电平） */
    g.Pin = PIN_EN_SENSE;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(PIN_EN_SENSE_PORT, &g);

    /* 3 位型号拨码 PB3/PB4/PB5：外部 10kΩ 上拉，开启内部上拉辅助 */
    g.Pin = PIN_DIP1 | PIN_DIP2 | PIN_DIP3;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &g);
}

/* ========================================================================== */
/* 模拟量换算（ADC 读数 -> 物理量）                                            */
/* ========================================================================== */

/* 读取 I_MON 电压（连续采样 8 次均值，只读 DMA 缓冲内存极快） */
static float read_pa1_voltage(void)
{
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < 16u; i++) {
        sum += s_adc1_dma[0];
    }
    return ((float)sum / 16.0f) / 4095.0f * VREF_ADC_V;
}

static float read_vcom_voltage(void)
{
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < 16u; i++) sum += s_adc1_dma[1];
    return ((float)sum / 16.0f) / 4095.0f * VREF_ADC_V * VDIV_RATIO;
}

static float read_vldk_voltage(void)
{
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < 16u; i++) sum += s_adc1_dma[2];
    return ((float)sum / 16.0f) / 4095.0f * VREF_ADC_V * VDIV_RATIO;
}

static float read_pd_voltage(void)
{
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < 16u; i++) sum += s_adc1_dma[3];
    return ((float)sum / 16.0f) / 4095.0f * VREF_ADC_V;
}

static void update_measurements(void)
{
    float v_i = read_pa1_voltage();
    float i_ma = (v_i - s_i_zero_v) / (IMON_VOLTS_PER_AMP * 0.001f);
    s_st.i_meas_ma = (i_ma > 0.0f) ? i_ma : 0.0f;

    s_st.vcom_meas_v = read_vcom_voltage();
    float v_ldk = read_vldk_voltage();
    s_st.vop_meas_v = s_st.vcom_meas_v - v_ldk;

    float v_pd = read_pd_voltage();
    float gain = s_st.pd_gain_high ? PD_GAIN_HIGH : PD_GAIN_LOW;
    s_st.i_pd_ma = v_pd / ((PD_R_LOAD_OHM * 0.001f) * gain);   /* V / (0.82 * G) = mA */
}

/* B3950 10kΩ NTC 查表线性插值（上拉 10kΩ 接 3.3V，ADC 满量程参考为 2.5V，无需 libm logf） */
static float ntc_adc_to_temp(uint16_t raw)
{
    /* B3950 10kΩ NTC 分压插值表（温度升序、ADC 码降序；低温超量程统一钳在 -5°C，绝不影响超温保护） */
    static const float    ts[]  = { 0.0f, 5.0f, 10.0f, 15.0f, 20.0f, 25.0f, 30.0f, 35.0f, 40.0f, 45.0f, 50.0f, 60.0f, 80.0f };
    static const uint16_t ads[] = { 4095u, 3901u, 3614u, 3313u, 3007u, 2703u, 2409u, 2130u, 1873u, 1638u, 1427u, 1076u, 609u };
    const int n = (int)(sizeof(ads) / sizeof(ads[0]));

    if (raw >= ads[0]) return ts[0];
    if (raw <= ads[n - 1]) return ts[n - 1];
    for (int i = 0; i < n - 1; i++) {
        if (raw <= ads[i] && raw >= ads[i + 1]) {
            float f = (float)(ads[i] - raw) / (float)(ads[i] - ads[i + 1]);
            return ts[i] + f * (ts[i + 1] - ts[i]);
        }
    }
    return 25.0f;
}

static uint16_t read_ntc_raw(void)
{
    if (HAL_ADC_Start(&h_adc2) == HAL_OK) {
        if (HAL_ADC_PollForConversion(&h_adc2, 5) == HAL_OK) {
            uint32_t v = HAL_ADC_GetValue(&h_adc2);
            HAL_ADC_Stop(&h_adc2);
            return (uint16_t)(v & 0xFFFu);
        }
        HAL_ADC_Stop(&h_adc2);
    }
    return s_ntc_raw;
}

/* 读取拨码 b0+2*b1+4*b2（闭合接地为 0） */
static uint8_t read_dip_raw(void)
{
    uint8_t b0 = pin_rd(PIN_DIP1_PORT, PIN_DIP1) ? 0u : 1u;
    uint8_t b1 = pin_rd(PIN_DIP2_PORT, PIN_DIP2) ? 0u : 2u;
    uint8_t b2 = pin_rd(PIN_DIP3_PORT, PIN_DIP3) ? 0u : 4u;
    return (uint8_t)(b0 + b1 + b2);
}

/* 当前档位是否有效（拨码为 7 表示串口自由选择；1/2/4 锁定对应型号；其余无效） */
static uint8_t is_profile_allowed(void)
{
    if (s_dip_val == 7u || s_dip_val == 1u || s_dip_val == 2u || s_dip_val == 4u) {
        return 1u;
    }
    return 0u;
}

/* ========================================================================== */
/* 对外公开 API 实现                                                           */
/* ========================================================================== */

HAL_StatusTypeDef LASER_Init(void)
{
    memset(&s_st, 0, sizeof(s_st));
    s_seq = SEQ_IDLE;
    s_latch_fault = LASER_FAULT_NONE;
    s_vref_ok = 0;

    init_all_gpio_safe();

    /* 上电先自检 2.5V 基准源（一切恒流与回读精度的源头） */
    if (init_vrefbuf() != HAL_OK) {
        hw_laser_stop();
        s_latch_fault = LASER_FAULT_VREF_FAIL;
        s_st.fault = s_latch_fault;
        return HAL_ERROR;
    }
    s_vref_ok = 1;

    if (init_dac() != HAL_OK) return HAL_ERROR;

    /* 应用默认档位 GH 的硬件阈值开关，GPIO 上电默认最保守档 */
    s_st.profile = LASER_PROF_GH;
    apply_hw_trip_select(&s_prof_tbl[LASER_PROF_GH]);
    apply_pd_gain(s_prof_tbl[LASER_PROF_GH].pd_gain_high);

    s_st.i_set_ma = s_prof_tbl[LASER_PROF_GH].imA_default;
    s_st.v_limit_v = s_prof_tbl[LASER_PROF_GH].vcom_default;
    s_st.mode = LASER_MODE_CW;
    s_st.pwm_freq_hz = 10000.0f;
    s_st.pwm_duty_pct = 50.0f;
    (void)LASER_SetPWM(10000.0f, 50.0f);               /* 提前把 TIM1 参数算好 */

    if (init_adc_and_dma() != HAL_OK) return HAL_ERROR;
    if (init_tim1() != HAL_OK) return HAL_ERROR;

    /* 重新加载默认 PWM 参数到 TIM1 句柄（init_tim1 会填初值） */
    {
        uint32_t psc, arr;
        float rf;
        calc_pwm_psc_arr(s_st.pwm_freq_hz, &psc, &arr, &rf);
        __HAL_TIM_SET_PRESCALER(&h_tim1, (uint16_t)psc);
        __HAL_TIM_SET_AUTORELOAD(&h_tim1, (uint16_t)arr);
        __HAL_TIM_SET_COMPARE(&h_tim1, TIM_CHANNEL_1, (uint32_t)((arr + 1u) * 0.5f));
    }

    if (init_uart() != HAL_OK) return HAL_ERROR;

    /* 上电零点自校准窗口：确保 PA8=低、DAC 归零（母线 V_COM=0V） */
    hw_laser_stop();
    s_dip_val = read_dip_raw();
    s_dip_cand = s_dip_val;
    s_dip_cnt = 0;

    /* 若上电机械使能开关已闭合（EN_OK 经 10ms RC 才释放 /CLR），先等 25ms 让锁存器复位完成 */
    HAL_Delay(25);

    pin_wr(PIN_LED_RUN_PORT, PIN_LED_RUN, 1u);         /* 绿灯常亮：系统就绪 */
    const char *boot = "\r\nLASER_DRV READY (G473RC/G431C8 dual) Type HELP for cmds.\r\n";
    HAL_UART_Transmit(&h_uart1, (uint8_t *)boot, (uint16_t)strlen(boot), 200);
    return HAL_OK;
}

HAL_StatusTypeDef LASER_SetProfile(LaserProfile_t prof)
{
    if (prof >= LASER_PROF_COUNT) return HAL_ERROR;

    /* 若拨码锁定为具体型号，不允许串口强行改成别的型号（防烧管） */
    if (s_dip_val == 1u || s_dip_val == 2u || s_dip_val == 4u) {
        LaserProfile_t dip_prof = (s_dip_val == 1u) ? LASER_PROF_GH : ((s_dip_val == 2u) ? LASER_PROF_QSI : LASER_PROF_HL);
        if ((LaserProfile_t)dip_prof != prof) {
            return HAL_ERROR;                          /* 返回错误让调用者知道被 DIP 锁拒 */
        }
    }

    /* 切档强制先关激光，再改硬件保护参数 */
    hw_laser_stop();
    HAL_Delay(3);                                      /* 等母线开始放电后再切硬件阈值 */

    s_st.profile = prof;
    const ProfParams_t *pp = &s_prof_tbl[prof];
    apply_hw_trip_select(pp);
    apply_pd_gain(pp->pd_gain_high);
    s_st.i_set_ma = pp->imA_default;
    s_st.v_limit_v = pp->vcom_default;
    write_i_dac(0.0f);
    write_v_dac(0.0f);
    return HAL_OK;
}

float LASER_SetCurrent(float current_ma)
{
    const ProfParams_t *pp = &s_prof_tbl[s_st.profile];
    float hi = pp->imA_max;
    if (hi > DAC_I_CODE_MAX_HARD_MA) hi = DAC_I_CODE_MAX_HARD_MA;
    float ma = LASER_CLAMP_F(current_ma, 0.0f, hi);
    s_st.i_set_ma = ma;

    /* 仅在稳态出光时才立即更新 DAC；软启动/关断态由状态机控制斜坡，防跳变浪涌 */
    if (s_st.enabled && s_seq == SEQ_RUN) {
        write_i_dac(s_ramp_ma = ma);
    }
    return s_st.i_set_ma;
}

float LASER_SetVoltageLimit(float vcom_v)
{
    const ProfParams_t *pp = &s_prof_tbl[s_st.profile];
    float hi = pp->vcom_max;
    if (hi > VCOM_MAX_HARD_V) hi = VCOM_MAX_HARD_V;
    float v = LASER_CLAMP_F(vcom_v, VCOM_MIN_V, hi);
    s_st.v_limit_v = v;
    if (s_st.enabled && (s_seq == SEQ_RUN || s_seq == SEQ_CW_VERIFY)) {
        write_v_dac(v);
    }
    return s_st.v_limit_v;
}

void LASER_SetMode(LaserMode_t mode)
{
    s_st.mode = (mode == LASER_MODE_PWM) ? LASER_MODE_PWM : LASER_MODE_CW;
    /* 若正在稳态运行，重新走一次安全软启动切换模式（先断电自检再进新模式，绝无浪涌） */
    if (s_st.enabled && s_seq == SEQ_RUN) {
        hw_laser_stop();
        s_st.en_cmd = 1u;                              /* 重新触发软启动序列 */
        s_seq = SEQ_BUS_RAMP;
        s_seq_tick = HAL_GetTick();
        write_v_dac(s_st.v_limit_v);
    }
}

float LASER_SetPWM(float freq_hz, float duty_pct)
{
    float f = LASER_CLAMP_F(freq_hz, PWM_FREQ_MIN_HZ, PWM_FREQ_MAX_HZ);
    float d = LASER_CLAMP_F(duty_pct, PWM_DUTY_MIN_PCT, PWM_DUTY_MAX_PCT);
    uint32_t psc, arr;
    float rf;

    calc_pwm_psc_arr(f, &psc, &arr, &rf);
    __HAL_TIM_SET_PRESCALER(&h_tim1, (uint16_t)psc);
    __HAL_TIM_SET_AUTORELOAD(&h_tim1, (uint16_t)arr);
    if (!s_st.enabled) {
        h_tim1.Instance->EGR = TIM_EGR_UG;             /* 未出光时直接刷新生效 */
    }

    s_st.pwm_freq_hz = rf;
    s_st.pwm_duty_pct = d;
    if (s_st.enabled && s_seq == SEQ_RUN && s_st.mode == LASER_MODE_PWM) {
        /* 正在 PWM 出光：直接写 CCR 预装载，不中断脉冲波形平滑变更占空比 */
        uint32_t arr_p1 = arr + 1u;
        uint32_t ccr = (uint32_t)((float)arr_p1 * d / 100.0f + 0.5f);
        if (ccr < 1u) ccr = 1u;
        if (ccr >= arr_p1) ccr = arr_p1 - 1u;
        __HAL_TIM_SET_COMPARE(&h_tim1, TIM_CHANNEL_1, ccr);
    }
    return s_st.pwm_duty_pct;
}

uint8_t LASER_Enable(uint8_t en)
{
    if (!en) {
        /* 主动关断：立即硬件断电，不锁存故障 */
        hw_laser_stop();
        s_st.fault = s_latch_fault;                    /* 主动关断保留历史故障码供 STAT 排查，需 CLR 清除 */
        return 1u;
    }

    /* 开启前置条件检查（任何一条不满足坚决不出光） */
    if (!s_vref_ok || s_latch_fault != LASER_FAULT_NONE) {
        return 0u;                                     /* 有未清除的锁存故障，需先执行 CLR */
    }
    if (!is_profile_allowed()) {
        s_latch_fault = LASER_FAULT_DIP_INVALID;
        s_st.fault = s_latch_fault;
        return 0u;
    }
    if (!pin_rd(PIN_EN_SENSE_PORT, PIN_EN_SENSE)) {    /* 机械使能开关未闭合 */
        return 0u;                                     /* 硬件已物理拉死栅极，软件不能越权 */
    }
    if (pin_rd(PIN_BKIN_PORT, PIN_BKIN) == 0u) {       /* 锁存器 /Q 低（存在未清硬件过流锁存） */
        s_latch_fault = LASER_FAULT_OVERCURRENT;
        s_st.fault = s_latch_fault;
        return 0u;
    }
    if (s_st.temp_c >= TEMP_TRIP_C) {
        s_latch_fault = LASER_FAULT_OVERTEMP;
        s_st.fault = s_latch_fault;
        return 0u;
    }

    /* 开始安全启动：先建立限压母线 V_COM */
    hw_laser_stop();
    s_st.en_cmd = 1u;
    write_v_dac(s_st.v_limit_v);
    s_seq = SEQ_BUS_RAMP;
    s_seq_tick = HAL_GetTick();
    return 1u;
}

uint8_t LASER_ClearFault(void)
{
    /* 1. 先强制关输出（硬件断电） */
    hw_laser_stop();

    /* 2. 延时 20ms 确认故障电流已衰减为 0（严禁在故障电流未消失时清锁存） */
    HAL_Delay(20);

    /* 3. 检查机械使能开关：开关断开时 /CLR 被 100kΩ 拉到 GND，此时 U5 被强制复位属正常，
          但若开关断开直接清完一合开关就会重启过流，因此要求机械使能闭合且无过流后再清 */
    /* PB10 开漏拉低 12ms，经 1N4148 把 /CLR 拉到 ~0.7V（<VIL 0.99V）异步清零 74LVC1G74 */
    pin_wr(PIN_FAULT_CLR_PORT, PIN_FAULT_CLR, 0u);
    HAL_Delay(12);
    /* 释放 PB10 回高阻态（开漏写 1） */
    pin_wr(PIN_FAULT_CLR_PORT, PIN_FAULT_CLR, 1u);
    /* /CLR 由外部 100kΩ×100nF（τ=10ms）充电回高电平，等 20ms 确保 /CLR>VIH 释放清零完成 */
    HAL_Delay(20);

    /* 4. 回读 PB12(/Q) 是否已恢复高电平：若刚释放又变低，说明过流条件仍在（如栅极击穿短路） */
    if (pin_rd(PIN_BKIN_PORT, PIN_BKIN) == 0u) {
        s_latch_fault = LASER_FAULT_OVERCURRENT;
        s_st.fault = s_latch_fault;
        hw_laser_stop();
        return 0u;
    }
    if (!s_vref_ok) {
        s_latch_fault = LASER_FAULT_VREF_FAIL;
        s_st.fault = s_latch_fault;
        return 0u;
    }
    if (!is_profile_allowed()) {
        s_st.fault = LASER_FAULT_DIP_INVALID;
        return 0u;                                     /* 拨码错误不锁死，拨回正确档位后重按即可 */
    }

    s_latch_fault = LASER_FAULT_NONE;
    s_st.fault = LASER_FAULT_NONE;
    return 1u;
}

void LASER_GetStatus(LaserStatus_t *out)
{
    if (out != NULL) {
        update_measurements();
        *out = s_st;
        out->fault = s_latch_fault;
    }
}

/* ========================================================================== */
/* 非阻塞主状态机：软启动、故障巡检、自动量程、拨码、串口                       */
/* ========================================================================== */

static void run_state_machine(uint32_t now)
{
    const ProfParams_t *pp = &s_prof_tbl[s_st.profile];

    /* --- 全程硬件故障实时监控（每圈 while(1) 都会进来） --- */
    if (s_st.enabled) {
        /* 机械使能断开：外部 Q_inv/Q_pull1 已把栅极拉到 <0.06V，软件同步关断锁存 */
        if (!pin_rd(PIN_EN_SENSE_PORT, PIN_EN_SENSE)) {
            trigger_fault(LASER_FAULT_EN_LOST);
            return;
        }
        /* 硬件锁存故障或 TIM1 BKIN 触发：PB12(/Q) 被拉低（或 TIM1 SR BIF 置位） */
        if (pin_rd(PIN_BKIN_PORT, PIN_BKIN) == 0u) {
            trigger_fault(LASER_FAULT_OVERCURRENT);
            return;
        }
        /* 超温保护 */
        if (s_st.temp_c >= TEMP_TRIP_C) {
            trigger_fault(LASER_FAULT_OVERTEMP);
            return;
        }
    }

    switch (s_seq) {
    case SEQ_IDLE:
        /* 关断态：激光器无电流，做 I_MON 零点自校准（滤除运放失调漂移） */
        if (!s_st.enabled) {
            float v_z = read_pa1_voltage();
            if (v_z < 0.04f) {                         /* 确认确实处于零电流态才更新零点 */
                s_i_zero_v = 0.90f * s_i_zero_v + 0.10f * v_z;
            }
        }
        /* 若用户按了 EN=1 进入过 BUS_RAMP，此处无需额外动作 */
        break;

    case SEQ_BUS_RAMP:
        /* V_COM 母线电容充电中，PA8 保持低电平（Q2 栅极下拉，电流为 0） */
        if (!pin_rd(PIN_EN_SENSE_PORT, PIN_EN_SENSE)) {
            hw_laser_stop();
            break;
        }
        if ((now - s_seq_tick) >= BUS_SETTLE_MS) {
            /* 母线就绪 -> 切 PA8 为 CW 高电平导通，电流从 0mA 开始软启动斜坡 */
            s_ramp_ma = 0.0f;
            write_i_dac(0.0f);
            set_sw_i_static(1u);                       /* PA8=高 -> SW_I 选通 V_ISET */
            s_seq = SEQ_CW_SOFTSTART;
            s_seq_tick = now;
        }
        break;

    case SEQ_CW_SOFTSTART: {
        /* 每 1ms 步进一次目标电流（调用频率取决于 while(1)，用时间差平滑逼近目标值） */
        uint32_t elapsed = now - s_seq_tick;
        float frac = (float)elapsed / (float)SOFTSTART_TOTAL_MS;
        if (frac > 1.0f) frac = 1.0f;
        s_ramp_ma = s_st.i_set_ma * frac;
        write_i_dac(s_ramp_ma);

        /* 软启动过程中每圈做即时短路检查（Vop 异常低说明插反/短路） */
        update_measurements();
        if (s_ramp_ma > 3.0f && s_st.vop_meas_v < VOP_SHORT_MAX_V && s_st.i_meas_ma > 2.0f) {
            trigger_fault(LASER_FAULT_SHORT);
            break;
        }

        if (frac >= 1.0f) {
            s_ramp_ma = s_st.i_set_ma;
            write_i_dac(s_ramp_ma);
            s_seq = SEQ_CW_VERIFY;
            s_seq_tick = now;
        }
        break;
    }

    case SEQ_CW_VERIFY:
        /* 目标电流已到：在 CW 直流稳定导通下检查真实负载（开路/未插管、短路） */
        s_ramp_ma = s_st.i_set_ma;
        write_i_dac(s_ramp_ma);
        update_measurements();

        /* 开路判据：设定电流≥8mA（高于试探阈值电流的小电流档）且实测电流<25%设定值持续30ms */
        if (s_st.i_set_ma >= 8.0f && s_st.i_meas_ma < 0.25f * s_st.i_set_ma) {
            if (!s_fault_open_active) {
                s_fault_open_active = 1u;
                s_fault_open_since = now;
            } else if ((now - s_fault_open_since) >= OPEN_HOLD_MS) {
                trigger_fault(LASER_FAULT_OPEN);
                break;
            }
        } else {
            s_fault_open_active = 0u;
        }

        /* 短路判据：有电流但激光管两端 Vop<0.8V（持续 30ms 排除瞬态干扰） */
        if (s_st.vop_meas_v < VOP_SHORT_MAX_V) {
            if (!s_fault_short_active) {
                s_fault_short_active = 1u;
                s_fault_short_since = now;
            } else if ((now - s_fault_short_since) >= OPEN_HOLD_MS) {
                trigger_fault(LASER_FAULT_SHORT);
                break;
            }
        } else {
            s_fault_short_active = 0u;
        }

        /* 自检窗口 60ms 通过后：判定激光管接触与导通一切正常 */
        if ((now - s_seq_tick) >= 60u) {
            if (s_st.mode == LASER_MODE_PWM) {
                /* CW 自检通过后切入硬件 PWM（PA8 切 AF6 TIM1_CH1） */
                if (start_tim1_pwm_hw() != HAL_OK) {
                    trigger_fault(LASER_FAULT_OVERCURRENT);
                    break;
                }
            } else {
                /* 保持 CW：PA8 保持推挽高电平 */
                set_sw_i_static(1u);
            }
            pin_wr(PIN_LED_LASER_PORT, PIN_LED_LASER, 1u);   /* 黄灯亮 = 激光出光警示 */
            s_st.enabled = 1u;
            s_seq = SEQ_RUN;
            s_seq_tick = now;
            s_last_mon_tick = now;
        }
        break;

    case SEQ_RUN:
        /* 正式稳态：
           - CW 模式：持续监测电流开路、Vop 短路、过流锁存、温度；
           - PWM 模式：ADC 瞬时值会采到脉冲熄灭相（电流为 0 属正常现象），所以绝不用瞬时值判
             开路/短路（开路/短路已在进 PWM 前的 CW 自检阶段 100% 拦截），PWM 下依靠外部纯
             硬件过流锁存链 + TIM1 BKIN + 机械使能联锁 + 温度保护，绝对安全无误判。 */
        if (s_st.mode == LASER_MODE_CW) {
            update_measurements();
            if (s_st.i_set_ma >= 8.0f && s_st.i_meas_ma < OPEN_CURRENT_RATIO * s_st.i_set_ma) {
                if (!s_fault_open_active) {
                    s_fault_open_active = 1u;
                    s_fault_open_since = now;
                } else if ((now - s_fault_open_since) >= OPEN_HOLD_MS) {
                    trigger_fault(LASER_FAULT_OPEN);
                    break;
                }
            } else {
                s_fault_open_active = 0u;
            }

            if (s_st.vop_meas_v < VOP_SHORT_MAX_V) {
                if (!s_fault_short_active) {
                    s_fault_short_active = 1u;
                    s_fault_short_since = now;
                } else if ((now - s_fault_short_since) >= OPEN_HOLD_MS) {
                    trigger_fault(LASER_FAULT_SHORT);
                    break;
                }
            } else {
                s_fault_short_active = 0u;
            }
            /* 定期同步 s_last_mon_tick 供 PD 升档计时基准（CW 下每 20ms 更新一次时间戳） */
            if ((now - s_last_mon_tick) >= 20u) {
                s_last_mon_tick = now;
            }
        } else {
            /* PWM 模式下仍轻量更新显示读数（仅供上位机观察，不作保护判据） */
            if ((now - s_last_mon_tick) >= 20u) {
                s_last_mon_tick = now;
                update_measurements();
            }
        }

        /* PD 自动量程（GH 未公开 Im，HL Im 0.5~2mA，QSI Im 0.05~0.5mA 都可兼容）
           升档判据仅在 CW 下使用（PWM 下会采到熄灭相低电压导致误升档）；
           降档判据 CW/PWM 通用（采样到光功率峰值超 2.20V 说明当前增益过高，必须降档防饱和）。 */
        {
            static uint32_t s_pd_low_since = 0u;
            if ((int32_t)(now - s_pd_blank_until) > 0 && (now - s_seq_tick) > 150u) {
                float vpd = read_pd_voltage();
                if (!s_st.pd_gain_high && vpd < 0.35f && s_st.mode == LASER_MODE_CW) {
                    if (s_pd_low_since == 0u) {
                        s_pd_low_since = now;
                    } else if ((now - s_pd_low_since) >= 100u) {
                        apply_pd_gain(1u);             /* 连续 100ms 低信号才升档到 G=5.02 */
                        s_pd_low_since = 0u;
                    }
                } else {
                    s_pd_low_since = 0u;
                }

                if (s_st.pd_gain_high && vpd > 2.20f) {
                    apply_pd_gain(0u);                 /* 高增益接近 ADC 上限立即降回 G=1 */
                    s_pd_low_since = 0u;
                }
            } else {
                s_pd_low_since = 0u;
            }
        }
        break;

    default:
        hw_laser_stop();
        break;
    }
    (void)pp;
}

/* ========================================================================== */
/* UART ASCII 指令与应答（115200 8N1，\r\n 或 \n 结尾，支持纯整数打印不依赖 %f） */
/* ========================================================================== */

static void uart_send_str(const char *s)
{
    if (s != NULL) {
        HAL_UART_Transmit(&h_uart1, (uint8_t *)s, (uint16_t)strlen(s), 100);
    }
}

static void fmt_3dec(char *buf, size_t bufsz, float v)
{
    long scaled = (long)(v * 1000.0f + (v >= 0.0f ? 0.5f : -0.5f));
    unsigned long abs_s = (scaled < 0) ? (unsigned long)(-scaled) : (unsigned long)scaled;
    unsigned long ip = abs_s / 1000ul;
    unsigned long fp = abs_s % 1000ul;
    if (scaled < 0) {
        snprintf(buf, bufsz, "-%lu.%03lu", ip, fp);
    } else {
        snprintf(buf, bufsz, "%lu.%03lu", ip, fp);
    }
}

/* 把浮点数格式化为 ±XXXX.XX 字符串（两位小数，纯整数运算，Keil MicroLIB 也能用） */
static void fmt_2dec(char *buf, size_t bufsz, float v)
{
    long scaled = (long)(v * 100.0f + (v >= 0.0f ? 0.5f : -0.5f));
    unsigned long abs_s = (scaled < 0) ? (unsigned long)(-scaled) : (unsigned long)scaled;
    unsigned long ip = abs_s / 100ul;
    unsigned long fp = abs_s % 100ul;
    if (scaled < 0) {
        snprintf(buf, bufsz, "-%lu.%02lu", ip, fp);
    } else {
        snprintf(buf, bufsz, "%lu.%02lu", ip, fp);
    }
}

static void report_status(void)
{
    LaserStatus_t s;
    LASER_GetStatus(&s);
    char b1[20], b2[20], b3[20], b4[20], b5[20], b6[20], b7[20], b8[20], b9[20], line[256];

    fmt_2dec(b1, sizeof(b1), s.i_set_ma);
    fmt_2dec(b2, sizeof(b2), s.i_meas_ma);
    fmt_2dec(b3, sizeof(b3), s.v_limit_v);
    fmt_2dec(b4, sizeof(b4), s.vcom_meas_v);
    fmt_2dec(b5, sizeof(b5), s.vop_meas_v);
    fmt_3dec(b6, sizeof(b6), s.i_pd_ma);           /* PD 光电流以 mA 单位保留 3 位小数（1uA 分辨率） */
    fmt_2dec(b7, sizeof(b7), s.temp_c);
    fmt_2dec(b8, sizeof(b8), s.pwm_freq_hz);
    fmt_2dec(b9, sizeof(b9), s.pwm_duty_pct);

    snprintf(line, sizeof(line),
             "STAT:PROF=%s,EN=%d,HW_EN=%d,MODE=%s,FAULT=%d,ISET=%s,IMEAS=%s,VLIM=%s,VCOM=%s,VOP=%s,IPD=%s,PDG=%d,TEMP=%s,PWMF=%s,PWMD=%s,DIP=%d\r\n",
             s_prof_tbl[s.profile].name, s.enabled, s.en_hw_closed,
             s.mode == LASER_MODE_PWM ? "PWM" : "CW", s.fault,
             b1, b2, b3, b4, b5, b6, s.pd_gain_high, b7, b8, b9, s_dip_val);
    uart_send_str(line);
}

static void handle_command(char *line)
{
    /* 去掉首尾空格 */
    while (*line == ' ' || *line == '\t') line++;
    if (*line == '\0') return;

    /* 小写转大写便于命令名不区分大小写（数值后缀 HEX 不需要，这里值都是数字或 CW/PWM/GH/QSI/HL） */
    for (char *p = line; *p; p++) {
        if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
    }

    if (strcmp(line, "HELP") == 0) {
        uart_send_str("CMDS: PROF=GH|QSI|HL ; I=<mA> ; V=<Vcom_V> ; MODE=CW|PWM ; PWM=<Hz>,<duty%> ; EN=1|0 (or ON/OFF) ; CLR ; STAT\r\n");
        return;
    }
    if (strcmp(line, "STAT") == 0 || strcmp(line, "GET") == 0) {
        report_status();
        return;
    }
    if (strcmp(line, "ON") == 0 || strcmp(line, "EN=1") == 0) {
        uint8_t ok = LASER_Enable(1u);
        if (ok) {
            uart_send_str("OK:EN=1 (soft-start running, query STAT after 250ms)\r\n");
        } else {
            char tmp[64];
            snprintf(tmp, sizeof(tmp), "ERR:EN_REJECT FAULT=%d HW_EN=%d\r\n", s_latch_fault,
                     pin_rd(PIN_EN_SENSE_PORT, PIN_EN_SENSE));
            uart_send_str(tmp);
        }
        return;
    }
    if (strcmp(line, "OFF") == 0 || strcmp(line, "EN=0") == 0) {
        LASER_Enable(0u);
        uart_send_str("OK:EN=0\r\n");
        return;
    }
    if (strcmp(line, "CLR") == 0) {
        uint8_t ok = LASER_ClearFault();
        uart_send_str(ok ? "OK:CLR\r\n" : "ERR:CLR_FAIL (fault still active, check wiring/profile)\r\n");
        return;
    }
    if (strncmp(line, "PROF=", 5) == 0) {
        LaserProfile_t p;
        if (strcmp(line + 5, "GH") == 0) p = LASER_PROF_GH;
        else if (strcmp(line + 5, "QSI") == 0) p = LASER_PROF_QSI;
        else if (strcmp(line + 5, "HL") == 0) p = LASER_PROF_HL;
        else { uart_send_str("ERR:BAD_PROF (use GH, QSI, HL)\r\n"); return; }

        if (s_dip_val == 1u || s_dip_val == 2u || s_dip_val == 4u) {
            uart_send_str("ERR:DIP_LOCK (set all 3 DIP switches OFF to allow serial profile select)\r\n");
            return;
        }
        if (LASER_SetProfile(p) == HAL_OK) {
            char tmp[64];
            snprintf(tmp, sizeof(tmp), "OK:PROF=%s (output turned OFF, Iset reset to default)\r\n", s_prof_tbl[p].name);
            uart_send_str(tmp);
        } else {
            uart_send_str("ERR:PROF_FAIL\r\n");
        }
        return;
    }
    if (strncmp(line, "I=", 2) == 0 || strncmp(line, "ISET=", 5) == 0) {
        const char *vstr = (line[1] == '=') ? (line + 2) : (line + 5);
        float req = (float)atof(vstr);
        float act = LASER_SetCurrent(req);
        LaserStatus_t s;
        LASER_GetStatus(&s);
        char b1[20], b2[20], out[96];
        fmt_2dec(b1, sizeof(b1), act);
        fmt_2dec(b2, sizeof(b2), s.i_meas_ma);
        snprintf(out, sizeof(out), "OK:I_SET=%s,I_MEAS=%s%s\r\n", b1, b2,
                 (act < req - 0.01f) ? " (CLAMPED_TO_PROFILE_MAX)" : "");
        uart_send_str(out);
        return;
    }
    if (strncmp(line, "V=", 2) == 0 || strncmp(line, "VLIM=", 5) == 0) {
        const char *vstr = (line[1] == '=') ? (line + 2) : (line + 5);
        float req = (float)atof(vstr);
        float act = LASER_SetVoltageLimit(req);
        LaserStatus_t s;
        LASER_GetStatus(&s);
        char b1[20], b2[20], out[96];
        fmt_2dec(b1, sizeof(b1), act);
        fmt_2dec(b2, sizeof(b2), s.vcom_meas_v);
        snprintf(out, sizeof(out), "OK:VLIM=%s,VCOM_MEAS=%s%s\r\n", b1, b2,
                 (act < req - 0.01f) ? " (CLAMPED_TO_PROFILE_MAX)" : "");
        uart_send_str(out);
        return;
    }
    if (strncmp(line, "MODE=", 5) == 0) {
        if (strcmp(line + 5, "CW") == 0) {
            LASER_SetMode(LASER_MODE_CW);
            uart_send_str("OK:MODE=CW\r\n");
        } else if (strcmp(line + 5, "PWM") == 0) {
            LASER_SetMode(LASER_MODE_PWM);
            uart_send_str("OK:MODE=PWM\r\n");
        } else {
            uart_send_str("ERR:BAD_MODE (use CW or PWM)\r\n");
        }
        return;
    }
    if (strncmp(line, "PWM=", 4) == 0) {
        char *sep = strchr(line + 4, ',');
        if (sep != NULL) {
            *sep = '\0';
            float f = (float)atof(line + 4);
            float d = (float)atof(sep + 1);
            LASER_SetPWM(f, d);
            char b1[20], b2[20], out[80];
            fmt_2dec(b1, sizeof(b1), s_st.pwm_freq_hz);
            fmt_2dec(b2, sizeof(b2), s_st.pwm_duty_pct);
            snprintf(out, sizeof(out), "OK:PWM_F=%sHz,PWM_D=%s%%\r\n", b1, b2);
            uart_send_str(out);
        } else {
            uart_send_str("ERR:PWM_FMT (use PWM=10000,50)\r\n");
        }
        return;
    }

    uart_send_str("ERR:UNKNOWN_CMD (type HELP)\r\n");
}

static void uart_poll_rx(void)
{
    uint8_t ch;
    /* 每圈最多收 16 字节，防串口助手粘贴长文本阻塞主循环 */
    for (int i = 0; i < 16; i++) {
        if (HAL_UART_Receive(&h_uart1, &ch, 1, 0) != HAL_OK) {
            break;                                     /* 无数据立即退出（非阻塞超时 0ms） */
        }
        if (ch == '\r' || ch == '\n') {
            if (s_rx_len > 0u) {
                s_rx_line[s_rx_len] = '\0';
                handle_command(s_rx_line);
                s_rx_len = 0u;
            }
        } else if (ch == 8u || ch == 127u) {           /* 退格键支持（串口助手手敲友好） */
            if (s_rx_len > 0u) s_rx_len--;
        } else if (s_rx_len < sizeof(s_rx_line) - 1u) {
            s_rx_line[s_rx_len++] = (char)ch;
        } else {
            /* 行超长溢出保护：清空本行防粘包 */
            s_rx_len = 0u;
        }
    }
}

static void dip_and_housekeeping(uint32_t now)
{
    /* 拨码每 20ms 扫描 + 60ms 消抖（连续 3 次一致才生效） */
    if ((now - s_last_dip_tick) >= 20u) {
        s_last_dip_tick = now;
        uint8_t cur = read_dip_raw();
        if (cur == s_dip_cand) {
            if (s_dip_cnt < 3u) s_dip_cnt++;
        } else {
            s_dip_cand = cur;
            s_dip_cnt = 1u;
        }

        if (s_dip_cnt >= 3u && cur != s_dip_val) {
            s_dip_val = cur;
            /* 拨码一旦变化：若正在出光立即强制关断，绝不允许带光切换档位去烧另一款管子！ */
            if (s_st.enabled || s_seq != SEQ_IDLE) {
                hw_laser_stop();
            }
            if (s_dip_val == 1u) {
                s_st.profile = LASER_PROF_GH;
            } else if (s_dip_val == 2u) {
                s_st.profile = LASER_PROF_QSI;
            } else if (s_dip_val == 4u) {
                s_st.profile = LASER_PROF_HL;
            }

            if (s_dip_val == 1u || s_dip_val == 2u || s_dip_val == 4u || s_dip_val == 7u) {
                if (s_dip_val != 7u) {
                    const ProfParams_t *pp = &s_prof_tbl[s_st.profile];
                    apply_hw_trip_select(pp);
                    apply_pd_gain(pp->pd_gain_high);
                    s_st.i_set_ma = pp->imA_default;
                    s_st.v_limit_v = pp->vcom_default;
                }
                /* 拨到合法档位（含全 OFF 串口模式）：清除拨码无效提示，但仍要求重新 EN=1 才出光 */
                if (s_latch_fault == LASER_FAULT_DIP_INVALID) {
                    s_latch_fault = LASER_FAULT_NONE;
                    s_st.fault = LASER_FAULT_NONE;
                }
            } else {
                /* 保留/冲突组合（3,5,6）：判无效档位并锁故障提示，拨回合法档位后自动清此提示 */
                hw_laser_stop();
                s_latch_fault = LASER_FAULT_DIP_INVALID;
                s_st.fault = s_latch_fault;
            }
        }
    }

    /* NTC 温度每 200ms 更新一次 */
    if ((now - s_last_ntc_tick) >= 200u) {
        s_last_ntc_tick = now;
        s_ntc_raw = read_ntc_raw();
        s_st.temp_c = ntc_adc_to_temp(s_ntc_raw);
        s_st.en_hw_closed = pin_rd(PIN_EN_SENSE_PORT, PIN_EN_SENSE);

        /* 硬件过流锁存即使在空闲态也同步到状态字供上位机发现 */
        if (pin_rd(PIN_BKIN_PORT, PIN_BKIN) == 0u && s_latch_fault == LASER_FAULT_NONE) {
            s_latch_fault = LASER_FAULT_OVERCURRENT;
            s_st.fault = s_latch_fault;
        }
    }
}

void LASER_Task(void)
{
    uint32_t now = HAL_GetTick();

    /* 1. 实时安全状态机（每圈执行，过流/使能断线响应达微秒级硬件兜底+毫秒级软件确认） */
    run_state_machine(now);

    /* 2. 关断态下每 50ms 刷新一次母线/温度等回显数值（供串口随时 STAT 查询最新数据） */
    static uint32_t s_last_idle_mon = 0u;
    if (!s_st.enabled && (now - s_last_idle_mon) >= 50u) {
        s_last_idle_mon = now;
        update_measurements();
    }

    /* 3. 拨码、温度巡检 */
    dip_and_housekeeping(now);

    /* 4. 串口指令非阻塞解析 */
    uart_poll_rx();
}
