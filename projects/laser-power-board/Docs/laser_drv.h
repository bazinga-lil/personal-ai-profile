/**
  ******************************************************************************
  * @file    laser_drv.h
  * @brief   通用三脚红光激光器驱动板固件接口（AC 接壳：GH06610A2KC / HL6358MG-A / QL65F73A）
  *
  *  支持 MCU（由 CubeIDE/CubeMX 工程预定义宏自动识别，无需手动改宏）：
  *    - STM32G473RCT6  (LQFP-64，首选)：工程宏 STM32G473xx
  *    - STM32G431C8U6  (UFQFPN48，兼容)：工程宏 STM32G431xx
  *  外部模拟与功率电路两颗 MCU 完全通用，换芯片只改引脚端口映射（已在本文件内完成）。
  *
  *  集成方式（CubeMX 只需做 3 件事）：
  *    1) 选择 MCU 型号（STM32G473RCT6 或 STM32G431C8U6），SYS -> Debug 选 Serial Wire；
  *    2) RCC 不开外部晶振，时钟树用 HSI(16MHz) -> PLL -> SYSCLK = HCLK = 170MHz，
  *       APB1 = 170MHz (DIV1)，APB2 = 170MHz (DIV1)（本驱动也会动态读取 TIM1 时钟频率）；
  *    3) 不要在 CubeMX 里勾选 DAC1 / ADC1 / ADC2 / TIM1 / USART1（本驱动内部自包含初始化
  *       时钟、GPIO、外设、DMA，使用 HAL 弱 MspInit 不会链接冲突，且不占用任何中断向量）。
  *    然后在 main.c 中：
  *       - HAL_Init() 与 SystemClock_Config() 之后调用  LASER_Init()；
  *       - while (1) 主循环里不断调用                 LASER_Task();
  ******************************************************************************
  */
#ifndef __LASER_DRV_H
#define __LASER_DRV_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32g4xx_hal.h"
#include <stdint.h>

/* ========================================================================== */
/* 一、双 MCU 物理引脚映射（G473RCT6 LQFP-64 与 G431C8U6 UFQFPN48 均已核对原厂手册） */
/* ========================================================================== */

/* 1. 模拟量输出 DAC1 */
#define PIN_DAC_I_PORT        GPIOA
#define PIN_DAC_I             GPIO_PIN_4    /* DAC1_OUT1：恒流幅值给定       G473=Pin18, G431=Pin12 */
#define PIN_DAC_V_PORT        GPIOA
#define PIN_DAC_V             GPIO_PIN_5    /* DAC1_OUT2：限压母线 V_COM 给定 G473=Pin19, G431=Pin13 */

/* 2. 模拟量输入 ADC */
#define PIN_IMON_PORT         GPIOA
#define PIN_IMON              GPIO_PIN_1    /* ADC1_IN2  I_LD 电流回读      G473=Pin13, G431=Pin9  */
#define PIN_VCOM_PORT         GPIOA
#define PIN_VCOM              GPIO_PIN_2    /* ADC1_IN3  V_COM 电压回读     G473=Pin14, G431=Pin10 */
#define PIN_VLDK_PORT         GPIOA
#define PIN_VLDK              GPIO_PIN_3    /* ADC1_IN4  LD 阴极电压回读    G473=Pin17, G431=Pin11 */
#define PIN_PDMON_PORT        GPIOB
#define PIN_PDMON             GPIO_PIN_0    /* ADC1_IN15 PD 光电流回读      G473=Pin24, G431=Pin17 */
#define PIN_NTC_PORT          GPIOC
#define PIN_NTC               GPIO_PIN_4    /* ADC2_IN5  板温 NTC 回读      G473=Pin22, G431=Pin16 */

/* 3. 控制与保护 GPIO */
#define PIN_PWM_S_PORT        GPIOA
#define PIN_PWM_S             GPIO_PIN_8    /* SW_I 选择：低=GND(灭)、高=V_ISET(亮)、AF6=TIM1_CH1  */
#define PIN_TH0_PORT          GPIOA
#define PIN_TH0               GPIO_PIN_0    /* SW_TH1 控制 TH_SEL0（默认低）  G473=Pin12, G431=Pin8 */
#define PIN_TH1_PORT          GPIOA
#define PIN_TH1               GPIO_PIN_7    /* SW_TH2 控制 TH_SEL1（默认低）  G473=Pin21, G431=Pin15*/
#define PIN_PD_GAIN_PORT      GPIOB
#define PIN_PD_GAIN           GPIO_PIN_1    /* SW_PD 控制：0=G1、1=G5.02      G473=Pin25, G431=Pin18*/
#define PIN_FAULT_CLR_PORT    GPIOB
#define PIN_FAULT_CLR         GPIO_PIN_10   /* 经 1N4148 清锁存 /CLR（开漏拉低有效）G473=Pin30, G431=Pin22 */
#define PIN_EN_SENSE_PORT     GPIOB
#define PIN_EN_SENSE          GPIO_PIN_2    /* 机械使能开关回读 EN_OK（高=开关闭合）G473=Pin26, G431=Pin19 */
#define PIN_BKIN_PORT         GPIOB
#define PIN_BKIN              GPIO_PIN_12   /* 74LVC1G74 /Q（低=故障锁存），TIM1_BKIN G473=Pin34, G431=Pin25 */

/* 4. 指示灯、拨码、预留人机接口 */
#define PIN_LED_RUN_PORT      GPIOC
#define PIN_LED_RUN           GPIO_PIN_13   /* 运行绿灯  G473=Pin2,  G431=Pin2  */
#define PIN_LED_LASER_PORT    GPIOB
#define PIN_LED_LASER         GPIO_PIN_14   /* 出光黄灯  G473=Pin36, G431=Pin27 */

#define PIN_DIP1_PORT         GPIOB
#define PIN_DIP1              GPIO_PIN_3    /* b0，GND 闭合为 ON  G473=Pin56, G431=Pin41 */
#define PIN_DIP2_PORT         GPIOB
#define PIN_DIP2              GPIO_PIN_4    /* b1                 G473=Pin57, G431=Pin42 */
#define PIN_DIP3_PORT         GPIOB
#define PIN_DIP3              GPIO_PIN_5    /* b2                 G473=Pin58, G431=Pin43 */

/* 预留 OLED（软件 I2C）与 EC11 编码器（本文件提供基础宏供扩展，不初始化占用以免影响复用） */
/* OLED_SDA = PB7 (G473=60, G431=45)，OLED_SCL = PB9 (G473=62, G431=47) */
/* EC11_A = PC6 (38/29)，EC11_B = PC10 (52/39)，EC11_KEY = PC11 (53/40) */
/* UART1: PA9 TX (43/31), PA10 RX (44/32)，板上 CH340C / 外部 TTL 焊盘 */

/* ========================================================================== */
/* 二、模拟电路换算常数（硬件设计定值，改动硬件参数时才需要改这里）            */
/* ========================================================================== */
#define VREF_ADC_V              2.500f      /* 片内 VREFBUF 2.5V（宏 SCALE1） */
#define VREF_ADC_3V3_V          3.300f      /* NTC 上拉电阻接在 3V3 上 */

#define RSENSE_OHM              10.0f       /* Rs = 10.0Ω 采样电阻 */
#define IMON_GAIN               4.0f        /* U3C 同相放大倍数 1+30/10 = 4.0 */
#define IMON_VOLTS_PER_AMP      (RSENSE_OHM * IMON_GAIN)  /* 40.0 V/A = 0.04 V/mA */
#define VDIV_RATIO              2.0f        /* V_COM 与 LD_K 分压 4.7k/4.7k */

#define PD_R_LOAD_OHM           820.0f      /* PD_A 对地 820Ω */
#define PD_GAIN_LOW             1.0f        /* 跟随器 G = 1.00 */
#define PD_GAIN_HIGH            5.02f       /* 1 + 40.2k/10.0k = 5.02 */

#define DAC_FULL_CODE           4095.0f
#define DAC_I_OFFSET_V          0.199583f   /* V_off = 2.5 * 249/(2870+249) */
#define DAC_I_K                 0.249f      /* V_ISET = 0.249*(Vdac - V_off)，对应 I = V_ISET/10Ω */
#define DAC_I_CODE_MIN_AMP      0.0f        /* 允许写入 DAC_I 的最小设定电流 0mA */
#define DAC_I_CODE_MAX_HARD_MA  50.0f       /* 模拟电路设计满量程 50mA（0.5V），任何 Profile 都不允许超过 */

#define VCOM_DAC_GAIN           2.0f        /* V_COM = 2 × V_DAC_V */
#define VCOM_MIN_V              3.2f        /* 限压母线设定下限 */
#define VCOM_MAX_HARD_V         4.5f        /* 硬件绝对上限 4.5V */

/* 保护阈值（软件判故） */
#define VOP_SHORT_MAX_V         0.80f       /* 软启动后 Vop < 0.8V 判短路/插反 */
#define VOP_NORMAL_MIN_V        1.10f       /* 正常导通时 LD 两端最小压降参考 */
#define VOP_NORMAL_MAX_V        3.10f       /* 正常导通时 LD 两端最大压降参考 */
#define OPEN_CURRENT_RATIO      0.55f       /* CW 下实测电流 < 0.55*Iset 判开路/未插管 */
#define OPEN_HOLD_MS            30u         /* 开路异常持续 30ms 才判故（避开电网/ADC 抖动） */
#define TEMP_WARN_C             42.0f       /* 板温报警提示（HL 管 Top 上限 50°C） */
#define TEMP_TRIP_C             45.0f       /* 板温超 45°C 强制关断保护 */

/* 限幅数值工具 */
#ifndef LASER_CLAMP_F
#define LASER_CLAMP_F(x, lo, hi)  ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#endif

/* ========================================================================== */
/* 三、类型定义                                                                */
/* ========================================================================== */

typedef enum {
    LASER_PROF_GH  = 0,     /* GH06610A2KC：默认 24mA，上限 30mA，硬锁 32.37mA (0,0) */
    LASER_PROF_QSI = 1,     /* QL65F73A  ：默认 27mA，上限 36mA，硬锁 39.97mA (0,1) */
    LASER_PROF_HL  = 2,     /* HL6358MG-A：默认 40mA，上限 48mA，硬锁 53.15mA (1,1) */
    LASER_PROF_COUNT = 3
} LaserProfile_t;

typedef enum {
    LASER_MODE_CW  = 0,     /* 常亮 */
    LASER_MODE_PWM = 1      /* 脉冲（先 CW 软启动自检通过后再切 PWM） */
} LaserMode_t;

typedef enum {
    LASER_FAULT_NONE        = 0,
    LASER_FAULT_OVERCURRENT = 1,    /* 硬件过流锁存触发（LMV331 + 74LVC1G74 已物理拉死栅极） */
    LASER_FAULT_SHORT       = 2,    /* LD 短路 / 插反（Vop < 0.8V） */
    LASER_FAULT_OPEN        = 3,    /* LD 开路 / 未插管 / 接触不良 */
    LASER_FAULT_OVERTEMP    = 4,    /* 板温超过 45°C */
    LASER_FAULT_EN_LOST     = 5,    /* 出光过程中机械使能开关被断开（硬件已同步拉死栅极） */
    LASER_FAULT_DIP_INVALID = 6,    /* 拨码开关处于保留组合（非 1/2/4/7），禁止出光 */
    LASER_FAULT_VREF_FAIL   = 7     /* VREFBUF 2.5V 启动失败，禁止出光 */
} LaserFault_t;

typedef struct {
    LaserProfile_t profile;       /* 当前保护档位 */
    LaserMode_t    mode;          /* 设定的输出模式 CW / PWM */
    uint8_t        enabled;       /* 当前是否实际在出光（1=出光中，0=关断） */
    uint8_t        en_cmd;        /* 用户软使能命令（EN=1/0） */
    uint8_t        en_hw_closed;  /* 机械使能开关状态（1=闭合正常） */
    uint8_t        pd_gain_high;  /* PD 当前量程：0=G1，1=G5.02 */
    float          i_set_ma;      /* 设定电流 mA */
    float          v_limit_v;     /* 限压母线 V_COM 设定值 V */
    float          pwm_freq_hz;   /* 实际 PWM 频率 Hz */
    float          pwm_duty_pct;  /* 实际 PWM 占空比 % */
    float          i_meas_ma;     /* ADC 实测 LD 电流 mA */
    float          vcom_meas_v;   /* ADC 实测 V_COM 母线电压 V */
    float          vop_meas_v;    /* 激光管实测两端电压 Vop = V_COM - V_LD_K */
    float          i_pd_ma;       /* 监控 PD 电流 mA */
    float          temp_c;        /* 板温 NTC 温度 °C */
    LaserFault_t   fault;         /* 最近一次锁存的软件故障码（硬件故障关断后需 CLR 清除） */
} LaserStatus_t;

/* ========================================================================== */
/* 四、用户 API（C 接口，直接调用即可控制激光器）                              */
/* ========================================================================== */

/**
 * @brief  初始化驱动板全部外设（时钟树由 main.c 配好 170MHz 后调用一次）
 * @retval HAL_OK=成功；HAL_ERROR=片内 VREFBUF 或外设初始化失败（此时禁止出光）
 */
HAL_StatusTypeDef LASER_Init(void);

/**
 * @brief  非阻塞周期任务：必须在 while(1) 中不断调用（内部使用 HAL_GetTick() 计时）
 *         负责：软启动斜坡、CW自检后自动切入PWM、过流/短路/开路/超温保护、PD自动量程、
 *               拨码档位管理、CH340C 串口 ASCII 指令解析与写后回读应答。
 */
void LASER_Task(void);

/**
 * @brief  切换激光器保护档位（内部强制先关闭激光输出）
 *         GH / QSI / HL 会自动重写：默认电流、软件电流上限、限压范围、硬件阈值开关 TH_SEL1/0、PD默认量程
 */
HAL_StatusTypeDef LASER_SetProfile(LaserProfile_t prof);

/**
 * @brief  设定恒流电流 mA（自动按当前 Profile 软件上限及 50mA 模拟满量程限幅）
 * @retval 实际生效的电流 mA（写后回读确认）
 */
float LASER_SetCurrent(float current_ma);

/**
 * @brief  设定限压母线 V_COM 电压 V（自动按当前 Profile 允许范围 3.2~Vmax 限幅）
 * @retval 实际生效的 V_COM 电压 V（写后回读确认）
 */
float LASER_SetVoltageLimit(float vcom_v);

/**
 * @brief  设定输出模式（CW 常亮 / PWM 脉冲）。若正在出光，安全重启软启动流程切换，无台阶浪涌。
 */
void LASER_SetMode(LaserMode_t mode);

/**
 * @brief  设定 PWM 参数（1Hz ~ 100kHz，占空比 1% ~ 99%）
 *         峰值电流仍等于 LASER_SetCurrent 设定的 Iset，绝不放大瞬时峰值电流！
 * @retval 实际占空比（频率实际值可由 LASER_GetStatus 查询 pwm_freq_hz）
 */
float LASER_SetPWM(float freq_hz, float duty_pct);

/**
 * @brief  软使能控制：
 *         en=1 -> 若机械使能闭合、档位有效、无锁存故障，则先 CW 软启动自检（电流斜坡上升），
 *                 成功后若设定模式为 PWM 则自动切入硬件 PWM 输出；失败置故障码并立即关断。
 *         en=0 -> 立即硬件关断输出（PA8 拉低、DAC 归零）。
 * @retval 1=命令已接受（或已关断）；0=被拒绝（机械使能未闭合/拨码无效/存在未清除锁存故障/正在保护锁死）
 */
uint8_t LASER_Enable(uint8_t en);

/**
 * @brief  清除锁存故障（硬件过流锁存 / 软件故障锁存）。
 *         严格执行安全解锁顺序：先强制关输出 -> 延时 20ms 确认电流归零 -> PB10 开漏拉低 10ms
 *         经 1N4148 清 74LVC1G74 锁存 -> 确认 PB12(/Q) 恢复高电平 -> 恢复可用（需重新 EN=1 才出光）。
 * @retval 1=清除成功；0=故障仍存在（如过流条件未消除），拒绝解锁出光。
 */
uint8_t LASER_ClearFault(void);

/**
 * @brief  读取全部实时状态与测量值（线程无关，主循环直接读）
 */
void LASER_GetStatus(LaserStatus_t *out);

#ifdef __cplusplus
}
#endif

#endif /* __LASER_DRV_H */
