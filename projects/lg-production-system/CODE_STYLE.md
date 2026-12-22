# 代码规范｜LG_Production_System

> 作者：李兆龙
> 适用范围：`LG_Production_System\**\*.cs`（含 `Forms`、`Controls`、`Core`、`UI` 等目录）。`*.Designer.cs` 由设计器生成，只要求格式统一，不手工加业务逻辑。
> 配套文件：根目录 `.editorconfig`（本规范的自动校验版）。改规则时两处同步，避免文档与工具打架。
> 现行版本：**v2.7**（2026-12-14）。本版删除固件升级窗体专项第 10 章，自动校验顺延为第 10 章；9.1–9.8 仍为全项目通用规则。版本沿革见附录 B。

## 目录

| 章节 | 内容 |
| --- | --- |
| 1 | 总则（文件头、文件格式、改动边界） |
| 2 | 命名 |
| 3 | 注释（成员、局部变量、外部类型、自检） |
| 4 | 语句块与条件 |
| 5 | 方法与逻辑 |
| 6 | 类型声明（禁止 `var`） |
| 7 | 数值与常量 |
| 8 | 日志 |
| 9 | 界面与交互通用规则（9.1–9.8） |
| 10 | 自动校验 |
| 附录 A | 速查对照表 |
| 附录 B | 版本沿革与历史整改 |

---

## 1. 总则

### 1.1 文件头、编码与排版

#### 1.1.1 文件头

除自动生成文件外，每个手写 `.cs` 文件从第一行起使用以下文件头；`@author` 全项目统一写 **李兆龙**：

```csharp
/*
 ******************************************************************************
 * @file    Master_Form.cs
 * @brief   主窗体：设备连接、测量运算、采样与界面导航入口
 * @author  李兆龙
 * @date    2026-12-12
 * @version v1.2.3
 ******************************************************************************
 * @attention
 *   仅描述本文件职责与边界；设备报文、密钥和设备指令不写入源码注释。
 ******************************************************************************
 */
```

- `@file` 必须与文件名完全一致；`@brief` 用一句话说明本文件职责，不写实现细节。
- `@author` 固定为 `李兆龙`，不接代写其他署名。
- `@date` 写文件首次创建日期（`yyyy-MM-dd`），后续修改不刷新；`@version` 与工程 `Version` 保持一致。
- `@attention` 可省略；需要时只写职责边界、线程或生命周期约束，不写协议报文、密钥或设备指令。
- 文件头首行必须写 `/*`，**不能写 `/**`**：`/**` 在 C# 中属于 XML 文档注释，未附着在语言元素上时会在 `GenerateDocumentationFile=true` 下触发 CS1587，导致第 11 节自检无法通过。
- 文件头是唯一允许的 `/* ... */` 块；其余注释仍按第 3 节使用 `///` 或 `//`。
- 参考示例中的 `#pragma region` 是 C++ 的分区方式；本项目为 C#，不移植该写法，继续按 1.1.2 使用注释小节标题。
- `*.Designer.cs`、`*.g.cs`、`AssemblyInfo.cs` 等自动生成文件不加文件头，避免被设计器或生成器覆盖。
- 文件头与第一个 `using` 之间空一行。

#### 1.1.2 文件、编码与排版

- UTF-8 **带 BOM**；行尾由 `.gitattributes` 统一管理：仓库内 LF、Windows 工作区 CRLF，文件末尾保留一个换行，行尾不留空格。
- 缩进 4 个空格，不用 Tab。
- 不使用 `#region` / `#endregion`，也不保留它们留下的空行；方法按调用顺序排列，分类靠注释小节标题。
- 连续空行最多一行。
- 单行不超过 120 字符（软上限）：超了优先拆逻辑或换行书写；字符串字面量、日志文本、`DllImport` 签名不受此限。
- `using` 排序：`System` 与 `System.*` 排在最前，其余按字母序接在后面，组与组之间不空行；未使用的引用删掉。

### 1.2 改动边界

- 只做命名、格式、注释类改动时，不碰逻辑；批量改完按第 3.5 节自检。
- 重构目标是简化，不是重写；禁止用正则表达式处理业务文本。
- 新增代码合并前必须通过第 11 节的校验命令。

---

## 2. 命名

| 规则 | 说明 | 示例 |
| --- | --- | --- |
| 大驼峰 | 类型、方法、属性、字段、常量统一用 PascalCase | `SendFrameAsync`、`FileNameFrameLength` |
| 字段可含下划线，但不得以下划线开头 | 下划线可作单词分隔符；禁止 `_port` 这类前缀，`g_` / `m_` / `gg_` 等匈牙利前缀同样禁止 | `SensorAPort`、`SensorA_Port` |
| 名称表意 | 名字要能直接读出用途 | `FirmwarePacketDataLength` 优于 `DataSize` |
| 避免缩写 | `cts`、`drv`、`r`、`t1` 一律展开；确需保留时加注释 | `dialogResult`、`packetStartTick` |
| 避免单字符 | 仅 `i`、`j` 等循环变量可保留；有语义的用全名 | `packetIndex` |
| bool 前缀 | `Is` / `Has` / `Can` 开头 | `IsInBootloader`、`IsFrameValid` |
| 集合用复数 | 数组、列表、选项集合 | `portNames`、`baudRateOptions` |
| 不与类型同名 | 避免与 `SerialPort`、`Timer` 等类型名冲突 | `DeviceSerialPort` |
| 时间单位写全 | 用 `Milliseconds`，不写 `Ms` | `HandshakeTimeoutMilliseconds` |
| 异步方法后缀 | 返回 `Task` 的方法以 `Async` 结尾 | `WaitForAckByteAsync` |

同一文件内必须风格统一；跨窗体统一现状见附录 B。

---

## 3. 注释

### 3.1 成员注释（方法、字段、属性、事件、常量、类型）

1. **格式固定**：`/// <summary>一句话</summary>`，写在声明上一行，用这一个标签包住。
2. **位置**：有 `[Attribute]` 时放特性**上**面；夹在特性与声明之间会报 CS1587。
3. **一个成员一条**：字段、属性、事件各自独立，不允许一条注释盖多个变量（三路缓冲、三个通道、两个定时器也要各写各的），不写“同上”。
4. **成员注释一律单行**；只有类或模块级、需要分点讲的线程模型说明可以写成多行 `/// <summary>` … `/// </summary>`。
5. **内容**：写用途、单位、取值范围、线程或生命周期约束，约 20 字；不复述类型、不重复字段名。协议号、魔数、`-1` / `0` 的特殊含义必须留下。
6. **XML 转义**：摘要里出现的 `<`、`&` 必须写成 `&lt;`、`&amp;`，否则编译报 CS1570。
7. 不写 `/* */`（文件头按 1.1.1 模板例外），不写多段 `<param>` / `<returns>`；需要提醒的入参含义并进 summary 那一句里。
8. 每个方法都要有注释：构造函数、事件处理器、私有工具方法、接口实现、`async` 方法一律覆盖，写清“做什么、何时被调用、失败返回什么”。

```csharp
/// <summary>串口收发锁，保护 RecvLen 与接收缓冲</summary>
private readonly object UartLock = new();

/// <summary>设备当前速度挡位索引，-1 表示未读到</summary>
private int SpeedLevelValue = -1;
/// <summary>设备当前灵敏度等级索引，-1 表示未读到</summary>
private int SensitivityValue = -1;
/// <summary>设备当前二值化百分比，-1 表示未读到</summary>
private int BinarizationValue = -1;

/// <summary>清串口收发缓冲：断开瞬间可能抛异常，这里只记日志，不让异步流程崩掉</summary>
private void TryClearPortBuffer(SerialPort port, string stage)

/// <summary>按地址读一个参数，超时后重读一次；两次都失败返回 0xFFFF</summary>
private async Task<int> ReadParamWithRetryAsync(SerialPort port, ushort address)
```

反例（一条注释盖三个字段，已禁止）：

```csharp
/// <summary>波形请求固定报文、解密密钥</summary>
private static readonly byte[] WaveRequest = { 0x02, 0x43, 0xB0, 0x02, 0x03, 0xF1 };
private static readonly byte[] WaveReadbackRequest = { 0x02, 0x43, 0xB0, 0x03, 0x03, 0xF0 };
private static readonly byte[] DecodeKey = { 0x8D, 0x74, 0x1F, 0xA3 };
```

### 3.2 局部变量、参数与语句注释

- 局部变量、方法参数、lambda 参数不是成员，`///` 放上去不生效（开文档生成时报 CS1587），一律用 `//`。
- 方法体内的语句注释、行尾短说明用 `//`；注释符后留一个空格：`// 串口`，不写 `//串口`。
- 行尾注释与代码之间空 **3 个空格**，不用 1 个空格，也不靠 Tab 把注释推到行尾。
- 连续三行以上的行尾注释对齐到同一列（按最长那行算）；不足三行、或中间夹着多行语句时不强求，改到哪行顺手对齐即可，不为此批量重排全文件。
- 短说明放行尾，稍长的放被说明代码的上一行；字段区统一放上一行。
- 复杂逻辑必须解释：协议帧结构、CRC 校验、握手时序、超时计算、缓存扫描策略。

```csharp
// 保留 25ms 给设备应答，再在 300ms 内取应答字节
await Task.Delay(25, cancellationToken);
int readCount = Port.BytesToRead;   // 本次可读字节数
```

### 3.3 外部类型注释

不是本项目创建、且类名看不出用途的类型（.NET BCL、AntdUI、Win32 封装等），在**首次声明处**说明“它是什么、为什么用它”：字段写 `/// <summary>…</summary>`，局部变量用 `//`。判断标准是“读代码的人是否一眼知道它是什么”，不是机械地给每个外部类型都加。

- **需要注释**：`StringBuilder`（可变字符串缓冲，避免反复拼接）、`StreamWriter`（文本文件写入器）、`UTF8Encoding`（UTF-8 编码，`true` 表示写 BOM）、`DataTable`（内存二维表）、`TaskCompletionSource`（把回调包装成可等待结果）、`BlockingCollection`（线程安全阻塞队列）、`GraphicsPath`（GDI+ 路径）、`StringFormat`（文本排版参数）、`GraphicsState`（保存的绘图状态）、`LinearGradientBrush`（线性渐变画刷）。
- **不需要注释**：`int`、`string`、`bool`、`byte[]`、`List<T>`、`Dictionary<TKey, TValue>`、`Task`、`Form`、`Control`，以及 `Button`、`Label`、`Timer`、`Stopwatch`、`Color`、`Rectangle`、`PointF`、`Graphics`、`Image` 这类名称已说明用途的类型。
- 名称看不出行为的调用（如 `Environment.TickCount64` 是开机以来的毫秒数、`serialPort.DiscardInBuffer()` 是丢弃接收缓冲）在调用处补一行 `//`。

```csharp
// StringBuilder：可变字符串缓冲，逐段拼接 CSV 表头
StringBuilder header = new StringBuilder();

// StreamWriter：文本写入器；UTF8Encoding(true) 写 BOM，Excel 打开 CSV 不乱码
using (StreamWriter writer = new StreamWriter(filePath, false, new UTF8Encoding(true)))
```

### 3.4 内容原则

- 注释写“为什么”，不复述代码本身。
- 代码改动时同步改注释，尤其是魔数的含义。
- 接口与抽象方法在声明处说明用途与实现约定，实现类只写与约定不同的地方；没有注释的方法视为没写完。

### 3.5 注释自检（每次批量改完跑一遍）

| 检查项 | 判据 | 目标 |
| --- | --- | --- |
| 分组注释 | 同一行 `///` 下面连续出现 2 条及以上成员声明 | 0 处 |
| 缺注释 | 成员缩进上的声明，上一行（跳过 `[Attribute]`）不是 `///` | 0 处 |
| 位置错误 | `///` 夹在特性与声明之间，或落在局部变量、语句上 | 0 处 |
| 编解码 | `dotnet build -p:GenerateDocumentationFile=true` | 0 处 CS1570 / CS1587 |
| 代码零改动 | 新旧文件都剥掉注释逐行比对，业务文件应 0 差异 | 0 差异 |

---

## 4. 语句块与条件

### 4.1 花括号与成员间距

所有 `if` / `else` / `for` / `foreach` / `while` / `lock` 必须块状，`{`、`}` 各占一行，不允许一行写完循环体或分支体。

```csharp
if (isFrameValid == true)
{
    ReceiveBuffer.RemoveRange(0, FileNameFrameLength);
    return frameBytes;
}
else
{
    e.Effect = DragDropEffects.None;
}
```

`switch` 的每个 `case` 也加花括号，`break` 留在块内：

```csharp
case Stage.Completed:
{
    Disconnect(sendEot: true);
    SyncConnectSwitchState();
    break;
}
```

成员之间不靠空行分段：`public` 与 `private` 区块的交界处不加空行，字段区里各条字段（含各自的 `/// <summary>`）紧挨着写；一个类内只保留三处空行——字段区结束、构造函数与方法区结束、事件与属性区结束。

### 4.2 条件一律显式比较

禁止裸布尔与取反：

```csharp
// 推荐
if (IsDisposed == true) { ... }
if (cancellationToken.IsCancellationRequested == false) { ... }

// 禁止
if (IsDisposed) { ... }
if (!cancellationToken.IsCancellationRequested) { ... }
```

### 4.3 运算符与优先级

`&&` 与 `||` 混用时必须加括号，避免优先级改变语义。

### 4.4 禁止紧凑条件表达式

一律展开成 `if / else` 或 `switch` 语句：

- 禁止三目运算 `条件 ? 值1 : 值2`；
- 禁止空合并 `a ?? b` 与空合并赋值 `a ??= b`；
- 禁止空条件访问 `a?.b` / `a?.b()`，先判空再访问；
- 禁止 `switch` 表达式（`x switch { ... }`），改用 `switch` 语句。

```csharp
// 推荐
int signedValue = rawValue;
if (rawValue >= 0x8000)
{
    signedValue = rawValue - 65536;
}

// 禁止
int signedValue = rawValue >= 0x8000 ? rawValue - 65536 : rawValue;
```

```csharp
// 推荐
if (PendingRead != null)
{
    PendingRead.TrySetResult(value);
}

// 禁止
PendingRead?.TrySetResult(value);
```

### 4.5 禁止表达式体成员

方法、构造函数、属性访问器一律写完整大括号：

```csharp
// 推荐
public int Count
{
    get
    {
        return ItemCount;
    }
}

// 禁止
public int Count => ItemCount;
public int Interval
{
    get => IntervalMilliseconds;
    set => IntervalMilliseconds = value;
}
```

这条只管成员声明；`list.Where(x => x.Visible)`、`form.Shown += (s, e) => { ... }` 这类委托与 LINQ 的 lambda 不受限制。

---

## 5. 方法与逻辑

1. 长流程拆方法：主方法只留骨架，细节下沉。

```csharp
// 主流程：两个阶段，一眼能读完
while (receivedAckCount < RequiredHandshakeAckCount)
{
    byte? ackByte = await SendWakeAndReadAckAsync(serialPort, wakeByte, cancellationToken);
    if (ackByte == Ack)
    {
        receivedAckCount = receivedAckCount + 1;
    }
    else
    {
        receivedAckCount = 0;
    }
}
```

2. 重复的“发送—等待—记录”抽成独立方法，不在循环里复制粘贴。
3. 优先展开写法，不用紧凑语法藏逻辑：

```csharp
// 推荐
byte[]? deviceInfoFrame = await WaitForFrameAsync(DeviceInfoTimeoutMilliseconds, cancellationToken);
if (deviceInfoFrame == null)
{
    throw new TimeoutException("第 5 次唤醒后未收到设备信息帧");
}

// 不推荐
byte[] deviceInfoFrame = await WaitForFrameAsync(...) ?? throw new TimeoutException(...);
```

4. 跨线程回调要写明线程归属（`DataReceived` 由后台线程触发，`BeginInvoke` 切回 UI 线程）。
5. 异步流程统一用 `async` / `await`，不写 `.Result`、`.Wait()`，避免死锁。

---

## 6. 类型声明（禁止 `var`）

1. 局部变量、`foreach` 循环变量、`out` 变量、`using` 声明一律写显式类型；`out` 写 `out int value`，不写 `out var value`。
2. 泛型集合的显式类型写全，类型名太长时可以换行再写。
3. `new()` 目标类型写法允许使用，因为左侧已经写明类型。
4. 例外只有一条：`var` 出现在字符串或注释里不算代码。

```csharp
// 推荐
List<AntdUI.Column> visibleCols = table.Columns.Where(c => c.Visible).ToList();
Dictionary<Type, Form> childForms = new();
byte[] frameBytes = new byte[6];

// 禁止
var visibleCols = table.Columns.Where(c => c.Visible).ToList();
var frameBytes = new byte[6];
```

---

## 7. 数值与常量

不使用常量字段，数字直接写在用它的位置，并在同一行或上一行用 `//` 说明含义。

```csharp
// 一帧 6 字节：循环取出缓冲中所有完整帧
while (bufferLength >= 6)
{
    // (byte) 强转不能省：传 int 字面量会选到装箱的 Array.IndexOf(Array, object, int, int)，恒返回 -1
    int headerIndex = Array.IndexOf(receiveBuffer, (byte)0x02, 0, bufferLength);
}

// 保留 25ms 给设备应答，再在 300ms 内取应答字节
await Task.Delay(25, cancellationToken);
byte? ackByte = await WaitForAckByteAsync(300, cancellationToken);
```

内联数值时容易踩坑：原来写成 `byte` 型常量的地方，改成 `int` 字面量后调用重载可能悄悄改变。凡是把 `byte` 值传给泛型方法（`Array.IndexOf<T>`、`List<T>.Contains` 等），都要显式 `(byte)` 强转，否则会走装箱重载并恒为不匹配。

同一个数值在多处出现时，每处都写数值，靠注释保持含义一致；不改用常量去“集中管理”。

---

## 8. 日志

日志是给现场排查用的，不是给开发者“证明代码跑到这里”用的。全项目统一成一套写法。

### 8.1 格式

`【类别】对象：内容`，一行说完一件事。类别固定六种：

| 类别 | 用在哪 |
| --- | --- |
| 【串口】 | 打开、关闭、被占用、设备拔出 |
| 【写入】 | 参数或命令下发的结果 |
| 【读取】 | 参数回读、全量程读取的结果 |
| 【界面】 | 窗口加载、文件保存、表格清空等界面动作 |
| 【警告】 | 可恢复的失败（超时、设备拒绝、未选择） |
| 【错误】 | 异常与不可恢复的故障 |

```csharp
Console.WriteLine($"【串口】参数设置：COM3 已打开，9600 8N1");
Console.WriteLine($"【写入】参数设置：速度挡位 索引=2");
Console.WriteLine($"【读取】参数设置：0x4010 回读=1");
Console.WriteLine($"【界面】示波器：CSV 已保存 D:\data.csv");
Console.WriteLine($"【警告】参数设置：0x4005 读超时，返回 0xFFFF");
Console.WriteLine($"【错误】参数设置：{ex.Message}");
```

“对象”填窗体或模块短名（`参数设置`、`固件升级`、`波形`），不用方法名充当类别（`【FormData_Reset】`、`【ResetData】` 这类都要改掉）。

### 8.2 密度与内容

1. 只在关键节点打，正常路径一个动作最多两条：开始一条、结果一条。
2. 失败和异常必须有日志，并带上能定位的数值（端口号、参数地址、错误码、回读值）；这些原始值只进日志，不得回填到界面文案（见 9.8）。
3. 禁止高频与重复日志：循环体内不逐条打印，定时刷新不每次打印，同一状态变化只打一次；确需观察高频数据先做限流（每 N 次或状态变化时才打）。
4. 日志文本用中文、短句、不加句号；不打印整帧十六进制，除非解析失败需要定位，此时只打印失败的那一帧。
5. 每个窗体至少覆盖：串口打开、串口关闭、关键命令失败；单文件密度 5~15 条。明显超出时按“一个流程一条”压缩，几乎没有日志的窗体补齐关键路径。
6. 纯绘制与算法类（`DataWaveform`、`Oscilloscope`、`LEDDigit`、环形缓冲区等）不强制条数，绘制/采样循环里绝对不允许打日志；`Warn_SlaveForm` 这类纯提示窗只保留异常日志。
7. 日志代码不得改变时序：不在 `DataReceived` 回调里做字符串拼接以外的工作，不在高频回调里刷新界面。

---

## 9. 界面与交互

目标：新增功能区要像原本就长在窗体里。判断标准是同事第一眼看不出哪一块是后加的——不引入新色号、新圆角、新字号。

9.1–9.8 是全项目通用规则。

### 9.1 美化代码归属（强制：Designer → 控件 → Skin）

界面美化按以下顺序落位，前一级能承载的，不得下沉到下一级：

| 优先级 | 位置 | 装什么 | 判定 |
| --- | --- | --- | --- |
| 1 | `Xxx.Designer.cs` | 设计期静态常量：颜色、字体、边框、圆角、阴影、尺寸坐标、`Dock`/`Anchor`、`TabIndex`、文本、字面量事件绑定 | 值在设计器属性面板里就是常量，打开设计器能直接预览 |
| 2 | `Controls/` 自定义控件 | Designer 无法表达、且需要自绘/交互/独立状态的视觉元素：HUD 背景、仪表靶环、步骤轨、主按钮、状态胶囊 | 需要 `OnPaint`、鼠标三态，或作为独立视觉单元复用 |
| 3 | `UI/XxxSkin.cs`（窗体皮肤类） | 运行时才成立的：动态创建的美化控件、依赖 `ClientSize`/DPI 的缩放布局、状态色切换、字体回退，以及前两级确实放不下的兜底 | 值要算、要随运行时状态变，或只能在窗体加载后确定 |

判断口诀：**静态常量进 Designer；绘制、交互、独立状态做成控件；要算、要随状态变、前两级都放不下才进 Skin。**

Skin 不是美化收纳箱：Designer 已经能写的静态值不要再抄进 Skin；能做成控件的自绘代码不要留在 Skin 的 `Graphics` 方法里。同一视觉元素只允许有一个美化归属，不得三处重复维护。

窗体 `Xxx.cs` 只保留业务逻辑（串口、定时器、协议、事件），构造函数只允许出现 `InitializeComponent()`、`Skin` 构造与 `Apply()`、`Skin.AttachBackdrop()` 和必要的布局事件转发；缩放由 Skin / `SkinLayoutEngine` 负责；状态色切换只能调 `Skin.SetState(...)`。

皮肤类约定：

- 命名 `XxxSkin`，放 `UI/` 目录，`internal sealed`；
- 构造时接收窗体与真正需要运行时改写的 Designer 控件引用；静态样式已在 Designer 写好的，Skin 不重复赋值；
- 运行时需要按控件名定位的，用 `HostForm.Controls.Find(name, true)`；Designer 的 `Name` 是皮肤类的定位契约，改名即视为破坏契约；
- 对外只暴露 `Apply()`、`AttachBackdrop()`、`AlignCardLayout()`、`SetState(...)` 这类语义入口；
- 皮肤类内部创建的美化控件由皮肤类自己持有，窗体不再回读；
- 皮肤类不写串口、定时器、协议等业务逻辑。

Designer 中写的静态颜色必须与 `StudioTheme` 常量同值，并在行尾用 3 个空格标注常量名（如 `LabelPortTitle.BackColor = Color.FromArgb(13, 21, 29);   // = StudioTheme.Surface`）。改主题时先改 `StudioTheme`，再批量替换 Designer 中的同值字面量；Skin 里只保留运行时状态色，不再抄静态色板。

禁止：

- 在窗体业务 `.cs` 中写 `Color.FromArgb(...)`、`new Font(...)`、`Radius = ...`（状态色必须走 `Skin.SetState`）；
- 把 `StudioTheme.Xxx` 字段引用、`UiFont(...)` 方法调用、`Controls.Add(new ...)`、`Graphics` 绘制写进 `InitializeComponent`——设计器无法解析，保存时会被重写丢失或直接拒绝加载；
- 把 Designer 能表达的静态颜色/字体搬进 Skin，或把能控件化的自绘逻辑留在 Skin；
- 禁止在窗体业务代码或 Designer 中恢复全局遍历换色；主题切换由 `ThemedWindow`、各窗体 `Skin` 与 `DesignerSurfaceBinder` 统一刷新。

### 9.2 卡片令牌（StudioTheme 色板，其他窗体照抄）

| 项 | 取值 |
| --- | --- |
| 容器 | `AntdUI.Panel`：`Back` 13,21,29（`Surface`）；`BackColor` 9,14,20（`BackgroundTop`）；`BorderColor` 26,39,50（`Hairline`）；`BorderWidth` 1；`Radius` 10；`Shadow` 6；`ShadowColor` 5,10,16 |
| 强调条 | 左上角 4 × 20，色 58,224,207（`Accent`），按 48 alpha 叠加 |
| 标题 | HarmonyOS Sans SC / 微软雅黑 11F 粗体、色 232,240,246（`TextPrimary`）；紧贴强调条右侧，与强调条垂直居中 |
| 说明文字 | 8.5F，色 88,102,116（`TextMuted`），右对齐，与标题同一行、贴卡片右内边距 |
| 分隔线 | `AntdUI.Divider`：`Thickness` 1、`ColorSplit` 26,39,50，y=58，左右各留 20px |
| 控件行 | y=72，行高 46，控件垂直居中；标签 10F、色 137,153,167（`TextSecondary`） |
| 卡片外边距 | 左右 20px，卡片之间 20px，宽度与上一张卡片相同 |

### 9.3 控件样式

- **下拉框**：`BackColor` 10,17,23（`ControlBack`）、`BorderColor` 34,52,63、`BorderActive` 58,224,207（`Accent`）、`BorderHover` 34,122,114（`AccentDim`）、`ForeColor` 232,240,246（`TextPrimary`）、字体 10.5F、`DropDownArrow=true`、`WheelModifyEnabled=false`（防滚动误改）。
- **数值输入**：`InputNumber`，单位放 `SuffixText`（如 `%`），`TextAlign=Center`，`ShowControl=true`；取值范围写在 `Minimum` / `Maximum` 上，不靠注释约束。
- **主操作按钮**：`DefaultBack` 14,74,72、`BackHover` 22,108,102、`BackActive` 9,50,49、`ForeColor` 175,236,230、`BorderWidth` 1、11F 粗体；按钮右边缘与结果框对齐，高度与同行控件一致。
- **固定值徽章**：`AntdUI.Label`，`BackColor` 10,17,23、`BorderColor` 34,122,114、`ForeColor` 58,224,207、`Radius` 6、数字字体 10.5F 粗体。

- **状态提示**：前缀“●  ”，颜色只取 `StudioTheme`：空闲 88,102,116（`TextMuted`）、进行中 245,181,76（`Warning`）、成功 74,222,128（`Success`）、失败 248,113,113（`Danger`）。

### 9.4 布局规则

- 在两张既有卡片之间插入新卡片时，下方卡片整体下移（y 增加“新卡片高 + 20”），窗体 `ClientSize` 同步增高；缩放由 `XxxSkin` / `SkinLayoutEngine` 在 `Shown` 与 `Resize` 统一处理，卡片内不写死像素缩放、不自行算 DPI。
- 卡片内按“标签—控件—标签—控件”成对排布，标签与控件间距 14~18px；右侧操作区用 1px 竖分隔线，与上方卡片的竖直分隔线对齐。
- 新增控件不得改动既有控件的 `Anchor`、`Dock`、`TabIndex` 语义；`Tab` 顺序按从左到右、从上到下连续编号。
- 依赖缩放结果的动态控件（靶环、页脚条、状态标注）位置由 `XxxSkin.AlignCardLayout()` 在 `Shown` 和 `SizeChanged` 时重算，不写进 Designer。
- 新增区只用本表的色号与字号；确需新色，先补进 `StudioTheme` 并注明用途，不在控件上直接写 `FromArgb` 造色。

### 9.5 交互与状态

- **成像参数区固定三项**：速度挡位（下拉，高速/中速/低速 → 索引 0/1/2）、灵敏度等级（下拉，6 档）、二值化百分比（数值输入，10~90，带 `%` 后缀）；参数地址 0x4005 / 0x4006 / 0x4007，与参数设置页共用同一套读写流程。
- **修改即写**：下拉框改选立即下发（选中的索引与设备当前值相同则跳过，不白写一次 Flash）；数值框改动后静置 0.4 秒只提交最终值（微调连点、按住连发都合并成一次），逐字输入不下发。
- **写后必回读**：`0x52` 选中地址 → 40ms → `0x57` 写值 → 300ms → 清接收缓冲 → 回读；回读不等且写后未满 1000ms，等到满 1 秒再清缓冲复读一次，仍不等才判失败（设备保存参数约需 1 秒）。
- **状态提示**：卡片右侧放状态文字，前缀“● ”，颜色只取 `StudioTheme`：空闲 88,102,116（`TextMuted`）、进行中 245,181,76（`Warning`）、成功 74,222,128（`Success`）、失败 248,113,113（`Danger`）；未连接时参数控件显示“请先连接”并置灰。
- **失败处理**：写入失败时界面回退到设备当前值、状态转红，记一条【警告】日志并弹 `Warn_SlaveForm` 提示；只读取失败（部分参数未读到）只把状态转红，不弹窗。参数读写撞上其他操作时同样弹提示“串口正在执行其他操作，请稍候”。
- **参数操作互斥**：参数读写期间停波形轮询、等 `IsWavePolling` 收尾、清串口缓冲；写挡位与灵敏度后设备会重启扫描，这段时间的波形超时静默处理，不记告警。操作期间只锁下拉框和读取按钮，**不要禁用二值化输入框**——按住微调时禁用会丢掉抬起事件，控件的连发计时器会一直按步长递减，一次点击写出一串值。

### 9.6 自定义美化控件（能控件化就控件化）

Designer 装不下的视觉元素，先判断能否做成控件；能做成控件的，不再写成 Skin 里的 `Graphics` 绘制或一堆 `Panel` 拼装：

- 判断顺序：Designer 属性面板能表达 → 留在 Designer；不能表达但需要自绘、三态或独立状态 → 做成 `Controls/` 控件；仍不能控件化 → 才进 `UI/XxxSkin.cs` 兜底。
- 放 `Controls/` 目录，命名按用途（`HudBackdropView`、`ResetSequenceView`、`ResetStepRail`、`ResetActionButton`）；
- 继承 `Control` 或 AntdUI 基类，所有颜色从 `StudioTheme` 取，不在控件内写死色号；控件默认样式在构造函数或 `OnPaint` 内完成；
- 对外只暴露最小状态入口（如 `Stage` 属性），重绘逻辑集中在 `OnPaint`，不在外部改内部子控件；无子控件的自绘控件优先，避免复合控件被缩放逻辑二次缩放错位；
- 背景、靶环、步骤轨、进度环这类纯绘制元素必须控件化：`HudBackdropView` 承载网格/辉光/括号/扫描线，Skin 只负责 `new`、`Dock = Fill` 和 `SendToBack`；
- 主按钮、开关等交互控件声明为 `public`，实例允许放在 Designer；静态外观能写 Designer 的写 Designer，鼠标三态留在控件内；
- 纯容器（卡片、页脚条）和文本标签继续用 AntdUI 基础控件：静态样式进 Designer，运行时状态由 Skin 驱动，不必为每个标签新建控件；
- 控件本身不引用具体窗体类型，保持可复用到其它窗体。

### 9.7 视觉验收

1. 1920 × 1080 下截“连接态”“未连接态”两张图，逐项核对：卡片间距 20px、右边缘与上方按钮对齐、强调条与标题基线齐、控件不压分隔线、文字不截断。
2. 与既有卡片并排看，色号、圆角、阴影、字号必须一致；新卡片不允许出现第二种强调色。
3. 按 80% 缩放后再看一遍，控件不重叠、不超出卡片边界。
4. 设计器只核对控件树与布局；颜色、字体、状态以运行态为准，Skin 兜底项必须在运行态截图验收。

### 9.8 信息暴露边界（生产界面）

适用于波形、参数、主界面等生产运行界面：**界面只显示用户能理解的对象、状态和下一步动作；命令字、寄存器地址、ACK / NAK、状态码、帧头帧尾和原始报文不得进入可见 UI。**

1. 禁止进入 Designer 文本、按钮文字、状态胶囊、页脚、Tooltip、空态、错误提示和确认框：`0x` 十六进制值（如 `0xA102`、`0x4005`、`0xB003`、`0x0100`、`0x000F`）、`ACK`、`NAK`、`SOH`、`ETX`、`EOT`、`CAN`、`XOR`、`6B FRAME`、原始字节流。
2. 原始协议值只允许出现在源码常量、注释、调试日志和测试报告；不得通过字符串插值拼进 `Label.Text`、`SetRegisterStatus(...)`、`ShowWarn(...)` 或 `ToolTip`。例如禁止 `$"寄存失败 · {reason}（0x{status:X4}）"`。
3. 状态码与界面文案分离：`DescribeSaveStatus(status)` 只返回中文原因；原始 `status` 只在 `Console.WriteLine` 记录。UI 状态行使用 `寄存失败 · {中文原因}`，不带括号代码。
4. 语义替代：`0xA102 / 0xA103` → 易失性 / 非易失性存储；`0xB002 / 0xB003` → 实时波形 / 寄存波形回读；`0x4005 / 0x4006 / 0x4007` → 速度 / 灵敏度 / 二值化；`0x0100` → 寄存成功；`0xFFFF` → 未读取到。
5. 需要多行失败原因时，状态标签至少 `240 × 36`，允许 2~3 行；分隔线、页脚随之下移，不允许裁切。状态行只写“原因 + 下一步”，不写“操作失败，请重试”。
6. 生产界面不得提供“工程模式 / 调试面板”展示报文；需要诊断时写日志文件或调试器输出。维护或诊断视图的信息不得复用到生产界面。
7. 代码评审与验收：在 Designer 和 UI 文案调用中搜索 `0x`、`ACK`、`NAK`、`SOH`、`ETX`、`XOR`、`6B FRAME`，生产界面应无命中；日志中的命中需确认不属于 UI 路径。

提交前运行 `pwsh Tools/ui-audit.ps1`，非 0 不提交。

---

## 10. 自动校验

`.editorconfig` 已配置：花括号强制、Allman 换行、禁止 `var`（`IDE0008`）、私有字段 PascalCase、常量 PascalCase、4 空格缩进、UTF-8 BOM、工作区 CRLF（仓库内 LF，由 `.gitattributes` 的 `eol=crlf` 管理）、`using` 分组排序（`dotnet_sort_system_directives_first`）、未使用引用提示（`IDE0005`）。

其中“字段名不得以下划线开头”无法用 Roslyn 命名规则表达（它只能约束前缀必填，不能约束“禁止某字符”），靠代码评审与本规范把关；`.editorconfig` 只保证大小写风格。行宽 120、行尾注释 3 空格与对齐、成员间距这三项同样没有 Roslyn 规则，靠评审和格式化后的肉眼检查。

| 场景 | 命令 |
| --- | --- |
| 保存时格式化 | VS / Rider 默认启用，违规处出现 `IDE0011`（缺花括号）等提示 |
| 命令行批量修格式（不动逻辑） | `dotnet format LG_Production_System.slnx --include LG_Production_System\Forms\DataWave_SlaveForm.cs` |
| 检查是否还有 `var` | `dotnet format style LG_Production_System.slnx --verify-no-changes --diagnostics IDE0008` |
| 检查注释位置 | `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true`（应 0 处 CS1570 / CS1587） |
| 清理未使用的 `using` | `dotnet format style LG_Production_System.slnx --diagnostics IDE0005` |
| 检查行尾 | `git ls-files --eol`（文本文件应为 `i/lf`、`w/crlf`；`w/lf` 说明工作区没按策略检出） |
| 检查生产界面是否泄漏协议码 | `Select-String -Path 'LG_Production_System\Forms\*.Designer.cs' -Pattern '0x[0-9A-Fa-f]|ACK|NAK|SOH|ETX|XOR|6B FRAME'`，应无命中；再抽查 `SetRegisterStatus` / `ShowWarn` 调用，命中仅允许出现在日志中 |

若希望在编译时也强制样式检查，可在 `.csproj` 增加：

```xml
<EnforceCodeStyleInBuild>true</EnforceCodeStyleInBuild>
```

注意：`flag == true` 这类显式比较，VS / Rider 会提示“可简化”，属于风格提示而非错误；团队保留显式比较，请在编辑器设置里关闭该检查，避免满屏黄线。

---

## 附录 A　速查对照表

| 不推荐 | 推荐 |
| --- | --- |
| `private SerialPort? g_port;` | `private SerialPort? DeviceSerialPort;` |
| `private SerialPort? _sensorAPort;` | `private SerialPort? SensorAPort;` |
| `private int Port_A;`（下划线，但不在开头） | 允许，保持 `Port_A` 即可 |
| `if (!IsDisposed) { ... }` | `if (IsDisposed == false) { ... }` |
| `if (ackByte == Can) throw new IOException(...);` | `if (ackByte == Can) { throw new IOException(...); }` |
| `for (...) frameBytes[i] = ...;` | `for (...) { frameBytes[i] = ...; }` |
| `catch (Exception ex) when (!ct.IsCancellationRequested)` | `when (ct.IsCancellationRequested == false)` |
| `int raw = value < 0 ? 65536 + rawValue : rawValue;` | `int raw = rawValue;` + `if (value < 0) { raw = 65536 + rawValue; }` |
| `string text = a ?? string.Empty;` | `string text = a;` + `if (text == null) { text = string.Empty; }` |
| `PendingRead?.TrySetResult(value);` | `if (PendingRead != null) { PendingRead.TrySetResult(value); }` |
| `// 波形请求固定报文、解密密钥`（一条盖三个字段） | 每个字段各写一条 `/// <summary>` |
| `[DllImport]` 与声明之间夹 `/// <summary>` | `/// <summary>` 放 `[DllImport]` 之上 |

---

## 附录 B　版本沿革与历史整改

### 版本沿革

- v2.7（2026-12-14）：删除第 10 章“固件升级窗体（Up_SlaveForm）”专项设计规范；自动校验顺延为第 10 章；9.8 生产界面信息暴露边界保留。
- v2.6（2026-12-14）：新增 9.8 生产界面信息暴露边界；日志 8.2 明确原始协议值只进日志。
- v2.5（2026-12-14）：界面通用规范扩充；附录 B 改为版本沿革与历史整改结构。
- v2.4（2026-12-14）：9.1 美化归属改为 Designer → 控件 → Skin 三级；9.6 同步；波特率复位窗背景迁为 `Controls/HudBackdropView.cs`。
- v2.3（2026-12-14）：增补 9.1/9.6 与 `StudioTheme` 色板。
- v2.2（2026-12-14）：全项目整改并回填附录 B；文件头首行 `/**` 改 `/*`，避免 CS1587。
- v2.1：增补排版规则：行宽 120 软上限、`using` 排序、行尾注释 3 空格与对齐、成员间距。
- v2.0：完成注释统一与界面章节；2026-12-12 增补文件头模板与作者署名。

### v2.0 及以前

> 以下为历年整改留档，**不再作为检查项**。其中“文档注释改 `//`”的做法已被 v2.0 的 `/// <summary>` 规范取代，仅作历史说明。

| 范围 | 已完成的统一项 |
| --- | --- |
| 全项目 | 删除 `#region`/`#endregion`（62 行、12 个文件）；连续空行压缩为最多一行；文件尾换行统一；表达式体成员改完整大括号；`var` 清零（26 个文件）；字段注释统一 |
| `Forms/Master_Form.cs` | 常量与配色字段整理、诊断埋点清理、`MaximumRecordRows` 内联为 2000 |
| `Forms/Set_SlaveForm.cs` | 11 个字段去下划线前缀；条件全部显式比较；单行语句补花括号；`var` 改显式类型；14 个常量内联；字段说明移到声明上一行；删 7 处复述方法名的签名注释；补全帧结构与异或校验说明 |
| `Core/HighPrecisionTimer.cs` | 9 个字段去前缀并加 `Is` 语义；文档注释改写；单行语句补花括号；2 个常量内联；`Ms` 后缀参数改全称 |
| `Controls/Oscilloscope.cs` | 40 个字段去前缀并避开属性重名；25 行文档注释改写；字段行尾说明移到上一行；条件显式比较 |
| `Core/FormAuto_Class.cs` | 5 个字典字段改大驼峰；3 个常量内联；7 处单行 `if` 补花括号；7 处裸布尔改显式比较；`var` 与单字母 lambda 参数改具名；`WM_SETREDRAW` 加来源说明 |
| `Controls/DataWaveform.cs` | 24 个 `_` 前缀字段改大驼峰；35 处单行 `if`/`lock` 补花括号；18 处布尔改显式比较；单字符局部与参数改具名；字段区集中到类顶部 |
| `Forms/DataWave_SlaveForm.cs` | 4 个 bool 字段加 `Is` 语义；11 个协议常量内联；26 处单行 `if`/`lock` 补花括号；21 处布尔改显式比较；`tcs`/`temp`/`tail` 等改名；空 `catch` 补说明 |
| `Forms/Up_SlaveForm.cs` | 13 个协议常量内联并在类顶部汇总含义；`var` 改显式类型；握手里程日志里的三目表达式改为 `if` / `else` 取模式名 |
| `Core/ConsoleHelper.cs` | 4 个字段改大驼峰；`SW_HIDE`/`SW_SHOW` 内联为 0/5 并加注释 |
| 注释专项（v2.0） | 方法、字段、属性、类型共 623 条统一为 `/// <summary>`；20 组共用注释拆成 51 条；10 处注释移到特性上方；局部变量与参数统一 `//` |
| 界面专项（v2.0） | 数据波形窗新增“成像参数”卡片：速度挡位、灵敏度等级、二值化百分比，写后 1 秒静默期回读确认 |

### v2.2 全项目整改（2026-12-14）

| 范围 | 已完成的统一项 |
| --- | --- |
| 文件头 | 27 个手写 `.cs` 全部补 `@file`/`@brief`/`@author`/`@date`/`@version` 头；首行统一 `/*`（原 `/**` 会被当成 XML 文档注释，触发 CS1587） |
| 类型命名 | `SerialPort_Class` → `SerialPortOpener`、`FormAuto_Class` → `FormAutoScaler`（方法 `Form_AutoSize` → `ApplyAutoScale`）、`Waveform_Decompress_Class` → `WaveformDecompressor`、`High_Precision_Timer` → `HighPrecisionTimer`，文件名同步 |
| 字段命名 | 5 个控制类 15 个下划线前缀字段改语义化大驼峰（`ToneValue`、`ProgressValue`、`StageIndex`、`NavItems`、`IsExpanded` 等）；`Oscilloscope_SlaveForm.DataTable` → `ResultDataTable`，且字段区上移到类顶部 |
| 紧凑语法 | 三目、`?.`、`??`、switch 表达式、表达式体访问器全部展开为块语句；`AlertGlyphView`/`ResetSequenceView`/`Warn_SlaveForm` 的 switch 表达式改 switch 语句 |
| 常量 | `TrendSparkline.MaxSampleCount`、`FirmwareProgressBar.segmentCount`、`Oscilloscope` 的 4 个缩放/缓冲常量、`DataWaveform.MinVisibleSamples`、`Set_SlaveForm` 的 `ConnectionHintIdle` 与 `rowHeight`、`Reset_SlaveForm.margin` 全部内联为字面量并保留含义注释 |
| 注释 | `Oscilloscope` 18 个、`DataWaveform` 12 个公有属性补 `/// <summary>`；3 个窗体类、`HighPrecisionTimer` 终结器补注释；方法注释按“每个方法一条”复核清零 |
| 长行 | 18 处超长方法签名、23 处超长调用按参数折行；剩余超限行仅为 XML/JSON 字符串字面量与关键词列表（规范豁免） |
| 可空性 | 可空性警告从 22 条降到 0：字段改声明处初始化、`sender` 改 `object?`、局部变量按 `if` 判空后赋非空值，不引入 `??` |
| 编码 | 全部手写文件统一 UTF-8 BOM + CRLF，文件尾保留单个换行 |

**验证结果**：`dotnet build -p:GenerateDocumentationFile=true` 0 错误、0 警告、0 处 CS1570/CS1587/CS1591；`dotnet format style --verify-no-changes`（IDE0008、IDE0005、IDE0011）全部通过。

### v2.3 界面规范增补（2026-12-14）

| 范围 | 已完成的统一项 |
| --- | --- |
| 规范 | 第 9 章新增 9.1“美化代码归属”：静态外观进 Designer、动态外观进 `UI/XxxSkin.cs`、业务 `.cs` 不再散写颜色字体；新增 9.6“自定义美化控件” |
| 色板 | 9.2–9.5 卡片令牌、控件样式、状态色全部换成 `StudioTheme` 色值（13,21,29 / 26,39,50 / 58,224,207 等），与旧 22,32,44 / 90,180,255 色板脱钩 |
| `Forms/Reset_SlaveForm` | 静态美化全部写入 Designer（页头、两张卡片、分隔线、标签、下拉框、固定值框、结果框、按钮、页脚）；动态控件、背景绘制、缩放后布局抽到 `UI/ResetSlaveFormSkin.cs`；窗体业务 `.cs` 只保留串口与事件 |
| 自绘按钮 | 新增 `Controls/ResetActionButton.cs`：圆角渐变、冷青描边、悬停/按下三态全部在 `OnPaint`，替换 `AntdUI.Button`，避免复合控件内部子控件被缩放器拆散；9.6 补充“运行时装饰”和“设计器交互”两类自定义控件的归属 |
| 缩放对齐 | `ResetSlaveFormSkin` 记录用户控件设计坐标、父客户区与设计字号，缩放后按比例还原；动态控件按父容器 DPI 比例创建，修复步骤轨超宽、第三节点被裁和字体二次放大 |

### v2.4 美化归属改为三级（2026-12-14）

| 范围 | 已完成的统一项 |
| --- | --- |
| 规范 | 9.1 从“Designer 或 Skin 两处”改为“Designer → 控件 → Skin”三级：Designer 能放尽放，Designer 放不了且能自绘/交互的做成控件，前两级都放不下的才进 Skin；9.6 同步“能控件化就控件化”，明确背景、靶环、步骤轨、进度环必须控件化 |
| 背景控件化 | 新增 `Controls/HudBackdropView.cs`：把 `ResetSlaveFormSkin` 中的 `Bitmap + PictureBox + PaintCyberBackdrop` 迁为自绘控件，Skin 只 `new`、`Dock = Fill`、`SendToBack`；删除位图重建与 `Image` 释放逻辑，`Dispose` 只释放字体缓存 |
| 分工复核 | 波特率复位窗保持：Designer 装静态色/字体/边框/圆角/阴影；`Controls/` 装背景、靶环、步骤轨、主按钮；`UI/ResetSlaveFormSkin.cs` 只装动态标注、状态色、缩放布局；业务 `.cs` 只装串口与事件 |

