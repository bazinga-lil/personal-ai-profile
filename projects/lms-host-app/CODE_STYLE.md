# 代码规范｜LMS_Production_System

> 作者：李兆龙
> 适用范围：`code/app/**`、`code/drv/**`、`code/ui/**`、`code/cfg/**` 下手写 `*.h` / `*.cpp`。`code/lib/**`（第三方库）、`code/dbg/qBreakpad/**`、`ui/meteral/**` 资源文件不在此列；QSS 见第 9 章。新界面统一用 C++ 构造（`Aui*` / `Bui*` 页面与控件），不再新增 `.ui` 文件。
> 配套文件：仓库根目录 `.clang-format`（本规范的自动格式化版）。改规则时两处同步，避免文档与工具打架。
> 参照基准：`LG_Production_System` 代码规范 v2.7（同一作者、同一章节骨架）；按 Qt 6 / C++17 改写之处见附录 C。
> 现行版本：**v1.1**（2026-12-26）。v1.0 首版；实测基线 `faeture/LZL-重构UI` @ `f803163`（阶段 0R 后）；v1.1 按用户纠正调整文件头、`.h` 一句话函数注释与 `/* 本地函数 --- */` 区段规则（见附录 B）。

## 目录

| 章节 | 内容 |
| --- | --- |
| 1 | 总则（文件头、文件格式、改动边界） |
| 2 | 命名 |
| 3 | 注释（函数、成员、外部类型、自检） |
| 4 | 语句块与条件 |
| 5 | 方法与逻辑 |
| 6 | 类型声明（`auto` 边界、`nullptr`、`override`、枚举） |
| 7 | 数值与常量 |
| 8 | 日志（`qDebug/qInfo/qWarning/qCritical`、类别、密度） |
| 9 | 界面与交互（9.1–9.8） |
| 10 | 自动校验 |
| 附录 A | 速查对照表 |
| 附录 B | 版本沿革与存量整改 |
| 附录 C | 与 LG 规范 v2.7 的对应与差异 |

---

## 1. 总则

### 1.1 文件头、编码与排版

#### 1.1.1 文件头

除第三方与自动生成文件外，每个手写 `.h` / `.cpp` 文件从第一行起使用以下文件头；`@author` 写文件创建者，AI 代写统一署名 **李兆龙**：

```cpp
/**
 ******************************************************************************
 * @file    aui_page_calibration.cpp
 * @brief   曲线校准页面：偏差 / 拟合曲线、型号信息与拟合结果展示
 * @author  李兆龙
 * @date    2026-12-24
 * @version v1.0.0
 ******************************************************************************
 * @attention
 *   仅描述本文件职责与边界；设备报文、密钥和设备指令不写入源码注释。
 ******************************************************************************
 */
```

- `@file` 必须与文件名完全一致；`@brief` 用一句话说明本文件职责，不写实现细节（存量 235 个文件中 180 个有 `@brief`）；新文件按模板写全，既有文件头保持原样、不主动补写或改写。
- `@author` 写文件创建者，后续修改**不覆盖**原作者（LMS 是多作者项目：`aui_page_calibration.h` 为黄锦华、`app_user_auth.h` 为杨灿淼）；函数级的作者规则见 3.1。
- `@date` 写文件首次创建日期（`yyyy-MM-dd`），后续修改不刷新。
- `@version` **不主动改动**：保持文件原有值（不改成 `v1.1` / `v1.0.0` 等，不随功能改动刷新）；新文件按模板填写。
- 文件头保持原样：不新建原文件头没有的 `@par 功能说明:` / `@par 日志:` 区块，不追加 `<table>` 更新日志行；只改任务要求的内容。
- `@attention` 可省略；需要时只写职责边界、线程或生命周期约束（如「仅在 UI 线程调用」），不写协议报文、密钥或设备指令。
- 首行写 `/**`（LMS 的 Doxygen 风格；与 LG 的 C# `/*` 不同——C++ 里 `/**` 不触发 CS1587 之类的编译告警）。
- 文件头是唯一允许的顶格块注释；其余注释按第 3 节使用 `/** @brief ... */`、`///<` 或 `//`。
- `code/lib/**`、`code/dbg/**` 等第三方 / 自动生成文件不加文件头，避免被上游覆盖。
- 文件头与第一个 `#include` 之间空一行。

#### 1.1.2 文件、编码与排版

- UTF-8 **无 BOM**（实测存量 235 个文件中 228 个无 BOM、7 个带 BOM；新文件与改到的文件统一无 BOM）。行尾由 `.gitattributes` 统一管理：仓库内 LF、工作区 CRLF（`* text=auto eol=crlf`；`code/lib/src/**`、`code/lib/inc/**`、`code/dbg/qBreakpad/**` 按 `-text` 保持上游原样），文件末尾保留一个换行，行尾不留空格。
- 缩进 4 个空格，禁止 Tab（`.clang-format`：`IndentWidth: 4`、`UseTab: Never`）。
- 大括号按 `.clang-format` 执行：函数、`if / else / for / while / switch / catch` 的左大括号独占一行（Allman），`class / struct / enum / namespace` 的左大括号接在声明行尾。
- 访问修饰符 `public:` / `private:` / `protected:` / `public Q_SLOTS:` / `Q_SIGNALS:` 顶格写，前后不空行；成员缩进 4 空格（`.clang-format`：`AccessModifierOffset: -4`、`EmptyLineBeforeAccessModifier: Never`）。
- 分支体、循环体一律成块，不允许单行 `if` / `for`（见 4.1）。
- 连续空行最多 1 行（`.clang-format` 的 `MaxEmptyLinesToKeep` 现为 2，评审按 1 行把关）。
- 单行 140 字符软上限：`.clang-format` 当前 `ColumnLimit: 0`（不自动折行），超长行优先拆逻辑或按参数折行；字符串字面量、日志文本、SQL 语句不受此限。
- 分段注释沿用存量模板：`.h` 用 `/* 头文件 --- */`、`/* 宏定义 --- */`、`/* 类定义 --- */`、`/* 函数声明 --- */`；`.cpp` 用 `/* 头文件 --- */`、`/* 宏定义 --- */`、`/* 全局变量 --- */`、`/* 本地函数 --- */`、`/* 函数 --- */`，末尾 `/* 结束 --- */`。区段下沿用 `#pragma region … #pragma endregion` 成对写法（VS / VS Code 折叠用，不参与编译）；region 与上方分段注释一一对应，不新增空 region（存量 211 个文件使用，保留）。`.cpp` 的文件级 `static` 辅助函数放在 `/* 本地函数 --- */` 区段内，不放 `/* 头文件 --- */` 区段（`#include` 与 `/* 宏定义 --- */` 之间）。
- 头文件保护宏沿用 `#ifndef _NAME_H_` / `#define _NAME_H_` … `#endif /* _NAME_H_ */`（与文件名全大写对应，如 `AUI_PAGE_CALIBRATION_H_`），不混用 `#pragma once`。
- `using namespace`：头文件禁止；`.cpp` 禁止 `using namespace std;`（全库 3 处存量，新增 0 处）。
- `#include`：配对头文件放第一行；`qt_header.h` 已聚合常用 Qt 头，新代码优先 `#include "qt_header.h"`，不逐个重复包含；其余按 `drv_*` / `bui_*` / `app_*` → Qt → 标准库整理。`.clang-format` 的 `IncludeBlocks: Merge` + `SortIncludes: CaseSensitive` 会对 include 块做大小写敏感排序，格式化后以编译通过为准；未使用的引用删掉。

### 1.2 改动边界

- 只做命名、格式、注释类改动时，不碰逻辑；批量改完按 3.5 自检并重新编译。
- 重构目标是简化，不是重写；禁止用正则直接改业务文本。批量改令牌名 / 标识符前先干跑，输出「文件 : 命中数」清单再改。
- UI 美化是独立改动：只改 UI 层（QSS / 令牌 / 控件样式与布局常数），不改 `code/app/**`、`code/drv/**`、`code/cfg/**`、`code/lib/**`、信号槽连接、数据库与通信（边界见《LMS 上位机 UI 美化设计方案》§1.2）。
- 不动工作区里已有的未提交改动，不 `git stash`、不还原；每个 commit 只 `git add` 本次任务文件，提交前 `git diff --stat` 复核。
- 新增代码合并前必须通过第 10 节的校验命令。

---

## 2. 命名

| 规则 | 说明 | 示例 |
| --- | --- | --- |
| 文件小写下划线 + 模块前缀 | 前缀与目录一一对应：`app_` 业务与数据、`drv_` 驱动与基础组件、`bui_` 基础控件 / 样式 / 弹窗、`aui_` 应用页面与业务控件、`cfg_` 配置格式 | `aui_page_calibration.cpp`、`drv_log_q.h`、`bui_style_file.cpp` |
| 类名 = 文件名大驼峰 | `aui_page_calibration.h` → `AuiPageCalibration`；一个文件多类时主类与文件同名，其余同前缀（如 `ElementCalibrationPlots`、`ElementCalibrationInfo`） | `AuiPageTest`、`BuiCustomPlotPreview`、`DrvSqlSync`、`AppUserAuth`、`CfgSqlFormat` |
| 函数 / 方法小驼峰、动词开头 | Qt 风格，见名知意 | `loadStyleFile`、`resolveTokens`、`applyThemeTokens`、`updateEmptyHintGeometry` |
| bool 方法 / 变量加 `is` / `has` / `can` / `need` | 返回布尔或布尔成员 | `isConnected`、`isPrivilegedRole`、`hasUpperCase`、`isConnect_T` |
| 槽函数 `slot` + 动作，事件回调 `on` + 事件 | 不新增 `slotsXxx` 复数前缀；信号 `signal` + 事件 | `slotSetValue`、`onPacketReceived`、`signalEnableSync` |
| 成员变量 `m_` + 小驼峰 | 类成员（含静态成员）统一 `m_`；存量 `_xxx` 前缀不再新增 | `m_stylefileNames`、`m_themeListeners`、`m_themeName` |
| 文件级静态变量 `s_` + 小驼峰 | 文件作用域 / 匿名命名空间全局 | `s_darkPalette`、`s_lightPalette`、`s_realName` |
| 常量全大写下划线 | `constexpr` / 枚举值；错误码带模块前缀 | `ERR_MOTOR_HOME_FAILED`、`DISABLED_STYLE` |
| 枚举 `enum class` 大驼峰 | 枚举值带类型 / 模块前缀，防重名 | `FittingState::F_ERROR`、`StateColor`、`LOG_LEVEL_t::LOG_WARNING` |
| 宏全大写下划线 | 只用于条件编译与头文件保护 | `DEBUG_QSS`、`QT_NO_DEBUG_OUTPUT` |
| 协议字段保持协议文档原名 | 与协议文档 / 设备定义一致，不自行「纠正」拼写 | `TR_ModleCode`、`isConnect_T`、`statusWord_T` |
| 避免缩写与单字符 | `idx`、`tmp`、`ptr`、`t1` 一律展开；仅循环下标 `i / j / k` 可保留 | `packetIndex`、`itemIndex` |
| 时间单位写全 | 不写 `Ms` / `ms` 后缀缩写 | `timeoutMilliseconds`、`saveTimeMilliseconds` |
| `objectName` 按 camelCase、首字母小写 | `objectName` 是 QSS 选择器契约，改名必须全库同步 QSS 与 cpp | `buttonMotorEN`、`chartEmptyHint`、`fittingInfoShowStatus` |

同一文件内必须风格统一。

---

## 3. 注释

### 3.1 函数注释（Doxygen 块，写在 `.cpp` 定义上方）

```cpp
/**
 * @brief   按主题令牌设置曲线画笔与图表基础样式
 * @param[in]  none
 * @return     none
 * @author  李兆龙
 */
```

1. **格式固定**：`/**` 起、`@brief` / `@param` / `@return` / `@author` / `*/` 收；无参数写 `@param[in]  none`，无返回值写 `@return     none`（与 2026 年新代码一致）。有参数时逐项写 `@param[in] 名字 说明`、`@param[out]`、`@param[in,out]`。
2. **覆盖范围**：构造函数、析构函数、事件处理器、槽函数、私有工具方法、接口实现一律覆盖——新增或修改的函数必须有；存量未写的，改到哪个函数补哪个。
3. **位置**：完整 Doxygen 块只写在 `.cpp` 定义上方；`.h` 头文件的函数声明处只写一句话注释说明函数是干什么的（`// ...`），不写 `@brief` / `@param` / `@return` / `@author` 的完整 Doxygen 块。
4. **内容**：写用途、单位、取值范围、线程或生命周期约束，约 20 字；不复述函数名与类型；失败返回什么必须写清（「失败返回 false」「返回 0xFFFF」「超时返回空字符串」）。
5. **`@author`**：新增函数写实际新增者（AI 代写统一 `李兆龙`）；修改既有函数**保持原作者不变**，不把 `@author` 改成自己。
6. 块注释内容不得出现 `*/`（会提前结束注释），改用行注释或改写。

### 3.2 成员与行尾注释

- 类成员（字段、枚举值、信号）注释写在声明行尾，格式 `///< 一句话`，与代码之间留 **3 个空格**（`.clang-format`：`SpacesBeforeTrailingComments: 3`），连续多行对齐到同一列：

```cpp
QLabel *emptyErrHint = nullptr;       ///< 偏差曲线空态提示
QLabel *emptyFittingHint = nullptr;   ///< 拟合曲线空态提示
```

- 方法体内的语句注释、局部变量与参数说明一律 `//`（Doxygen 不认局部变量的 `///<`）；注释符后留一个空格 `// 串口`，不写 `//串口`。
- 短说明放行尾（与代码隔 3 个空格），稍长的放被说明代码的上一行；字段区统一放行尾或上一行，同一类内保持一种。
- **一条注释只管一个成员**，不允许一条注释盖多个字段 / 多个信号，不写「同上」。
- 注释写「为什么」与约束，不复述代码；协议帧结构、CRC / 校验、握手时序、超时计算、查重键（`serial_number_T/R → hard_id_T/R`）、缓存与线程归属等复杂逻辑必须解释。
- 代码改动时同步改注释，尤其是魔数的含义与单位。

### 3.3 外部类型与库注释

不是本项目创建、且名字看不出用途的类型或调用（qBreakpad、QCustomPlot、Eigen、QXlsx、MathGL 等），在**首次声明 / 调用处**用 `//` 说明「它是什么、为什么用」：

- **需要注释**：`QScopedPointer`（作用域结束自动 delete 的智能指针）、`QSharedPointer`、`std::function`（可保存的回调）、`QMutexLocker`（作用域锁）、`QMetaObject::invokeMethod`（把调用投递到目标对象所属线程执行）。
- **不需要注释**：`QString`、`QVector`、`QMap`、`QTimer`、`QLabel`、`QPushButton` 等名称已说明用途的 Qt 类型。

```cpp
// QMetaObject::invokeMethod：跨线程把回调投递回 UI 线程执行
QMetaObject::invokeMethod(this, [this, ok, msg]() { updateLoginState(ok, msg); }, Qt::QueuedConnection);
```

### 3.4 内容原则

- 注释写「为什么」，不复述代码本身。
- 接口与抽象在声明处说明用途与实现约定，实现处只写与约定不同的地方；没有注释的新增函数视为没写完。

### 3.5 注释自检（每次批量改完跑一遍）

| 检查项 | 判据 | 目标 |
| --- | --- | --- |
| 缺函数注释 | 新增 / 修改的 `.cpp` 函数定义上方不是 `/**`（构造、析构、槽、事件同样算） | 0 处 |
| 头文件函数注释 | 新增 / 修改的 `.h` 函数声明缺少一句话用途注释，或写成 `@brief` / `@param` / `@return` / `@author` 的完整 Doxygen 块 | 0 处 |
| 分组注释 | 一条成员注释下面连续出现 2 条及以上成员声明 | 0 处 |
| 位置错误 | `///<` 写在局部变量或语句上；`@param` 与函数签名不一致 | 0 处 |
| 作者覆盖 | 修改既有函数时把 `@author` 改成自己 | 0 处 |
| 代码零改动（专项清理时） | 新旧文件剥掉注释逐行比对 | 0 差异 |

---

## 4. 语句块与条件

### 4.1 花括号

`if` / `else if` / `else` / `for` / `while` / `switch` / `try-catch` 必须块状，`{`、`}` 各占一行（Allman）；不允许一行写完分支体或循环体，也不允许 `if (x) return;`。

```cpp
if (this->chartErr != nullptr)
{
    this->chartErr->applyThemeTokens();
}
else
{
    qWarning() << "【界面】曲线校准：偏差图表未创建";
}
```

`switch` 的每个 `case` 也加花括号，`break` 留在块内：

```cpp
switch (state)
{
    case FittingState::F_IDLE:
    {
        break;
    }
    default:
    {
        break;
    }
}
```

### 4.2 条件

- **布尔变量显式比较**：新增 / 修改的代码里写 `if (isConnected == true)` / `if (isConnected == false)`，不用 `!` 取反（与 LG 4.2 同）。
- **指针判空显式比较**：写 `if (ptr == nullptr)` / `if (ptr != nullptr)`，不写 `if (!ptr)` 或 `if (ptr)`（这条按 C++ 惯例替代 LG 的裸布尔写法）。
- 字符串 / 容器判空写 `str.isEmpty()` / `list.isEmpty()`，不写 `list.size() == 0` 以外的隐式转换；整数比较写显式关系运算。
- `&&` 与 `||` 混用时必须加括号，避免优先级改变语义。
- 禁止在条件表达式里赋值（`if ((count = read()) > 0)` 拆成两步）。
- 禁止三目运算符 `条件 ? 值1 : 值2`，一律展开成 `if / else` 或 `switch`；存量不动，新代码 0 处。

```cpp
// 推荐
int signedValue = rawValue;
if (rawValue >= 0x8000)
{
    signedValue = rawValue - 65536;
}

// 禁止
int signedValue = rawValue >= 0x8000 ? rawValue - 65536 : rawValue;
```

- 禁止 `goto`；`if / else if` 链超过 4 个分支改 `switch` 或状态表。

---

## 5. 方法与逻辑

1. **长流程拆方法**：主方法只留骨架，细节下沉。例：`AppSqlCalibration::saveRecord` 负责查重与分派，`mergeCurveRecord` / `mergeFittingResultText` 负责合并细节。单函数建议 ≤ 80 行、嵌套 ≤ 3 层。
2. **早返回**：先处理失败与边界条件，主逻辑保持一级缩进。
3. **重复流程抽独立方法**：「构造—校验—发送—记录」不在循环里复制粘贴；重复的发送—等待—记录写法抽成一个方法。
4. **信号槽**：统一新式函数指针语法 `connect(sender, &Class::signal, this, &Class::slot)`（全库 320 处 `connect`，`SIGNAL()` / `SLOT()` 宏 0 处，不得回退）；lambda 捕获写显式 `[this]`；跨线程连接注明 `Qt::QueuedConnection` / `Qt::DirectConnection`。
5. **跨线程回 UI 线程**：串口 / 网络 / 数据库回调在后台线程执行，更新界面必须切回 UI 线程（`QMetaObject::invokeMethod(..., Qt::QueuedConnection)` 或排队信号，全库 56 处 `invokeMethod`）；线程归属写进 `@brief` 或文件 `@attention`（如 `app_user_auth.h` 的「仅在 UI 线程调用；回调统一投递回 UI 线程执行」）。
6. **不阻塞 UI 线程**：不在界面线程做长耗时等待、循环计算或同步网络查询；耗时任务异步执行，完成后按第 5.5 条回主线程通知界面。
7. **对象生命周期**：`QObject` 用父子关系管理（`new QLabel("提示", this)`），有归属的 `new` 必须给 parent 或交给成员智能指针（`QScopedPointer` / `QSharedPointer` / `std::unique_ptr`）；禁止裸 `new` 后没有释放路径。
8. **写操作带校验与容错**：写后回读、超时重试、空数据防护、数据入库幂等（保存前按序列号 / 硬件 ID 查找，存在则更新原记录、不新建重复记录）；这是项目红线，写数据库 / 串口 / 配置的代码必查。
9. **数据库**：新增 SQL 一律 `QSqlQuery::prepare` + `bindValue` 参数化，禁止字符串拼接 SQL；`exec()` 必须检查返回值并记录 `lastError().text()`；多步写操作包在事务里。
10. **失败返回约定**：同步函数用 `bool` 返回成功 / 失败（失败已记日志）；异步接口用回调（`bool ok, const QString &msg`，如 `AppUserAuth::login`）；不吞异常、不写空 `catch`。
11. **构造函数只做初始化**：初始化成员、建立信号连接、加载必需数据；不在构造函数里阻塞等待、读网络或弹模态框。
12. **注释与代码同步**：修改行为同步修改 `@brief`、`@param`、`@return`。

---

## 6. 类型声明

1. **显式类型优先**：局部变量、成员、参数、返回值一律写全（`int count = 0;`、`double distance = 0.0;`），不用 `auto` 推导基础数值类型。
2. **`auto` 边界**（现有 849 处 `auto`，存量不动，新代码从严）：允许用于 `new` 表达式指针（`auto layout = new QVBoxLayout(widget);`）、迭代器、lambda 变量、模板返回类型冗长且右侧已写全类型的场景；禁止 `auto` 用于函数参数（泛型 lambda 除外）与函数返回类型。
3. **空指针统一 `nullptr`**：禁止 `NULL` 与用 `0` 当空指针（存量 43 处 `NULL` 列为整改，新代码 0 处）。
4. **重写虚函数写 `override`**（不重复写 `virtual`）；覆写析构同样写 `override`。
5. **新枚举一律 `enum class`**（现有 10 处 `enum class`，如 `FittingState::F_ERROR`）；存量 `enum Xxx_t` 不强制改，不新增不带作用域的枚举。
6. **定宽整数**：协议字段、寄存器、硬件长度用 `uint8_t / uint16_t / uint32_t / int32_t`（`<cstdint>`）；界面索引、计数用 `int`。
7. **成员必须初始化**：在声明处给默认值（`= nullptr`、`= 0`、`= false`）。
8. **智能指针**：`QObject` 树之外的资源用 `QScopedPointer` / `QSharedPointer`（全库 137 处）或 `std::unique_ptr`；禁止裸 `delete` 非本类新建的对象。
9. **浮点**：比较用 `qFuzzyCompare` 或容差，不写 `==`；整数除法要浮点结果时先 `static_cast<double>`，不依赖隐式转换。
10. **`const` 正确性**：不修改成员的成员函数加 `const`；不修改的 Qt 容器与自定义对象参数用 `const T &`；大容器不按值传递。
11. **前置声明**：头文件用前置声明（`class DrvSettings;`）替代无谓 include；用到值类型成员时必须完整 include；头文件不 `using namespace`。
12. **临时变量写语义名**：不用 `tmp`、`temp`、`t`、`flag`，写 `packetLength`、`isFrameValid` 这类名字。
13. **头文件不定义可变全局变量**；单例用 `instance()` / `getInstance()`（`AppFittingControl::getInstance()`、`AppModelConfig::instance()`）。
14. **默认参数只写在头文件声明处**，定义处不重复。

---

## 7. 数值与常量

1. **单处出现、语义自明的数值**直接写在用它的位置，同行或上一行用 `//` 注释含义与单位（与 LG 第 7 章同）：`buffer.resize(4096);   // 单帧最大 4 KB`。
2. **多处出现同一含义的数值**（协议地址、超时、重试次数、缓冲长度、步长、识别键）提为 `constexpr` 一处定义（文件内匿名命名空间或类内 `static constexpr`），不允许复制多份数值靠注释保持同步。
3. **`#define` 只用于条件编译与头文件保护**（`DEBUG_QSS`、`QT_NO_DEBUG_OUTPUT`）；禁止用 `#define` 定义数值常量，改用 `constexpr`。
4. 十六进制数字母大写（`0xFF`、`0x4005`）；寄存器地址、命令码加注释写含义；状态字按位判断写显式掩码 `(status & STATUS_MASK_XXX) != 0`，不写裸位移魔数。
5. **单位统一**：长度 mm、时间 ms（名字写全 `Milliseconds`）、角度 deg；百分比 0~100 与 0~1 必须在名字或注释里写明是哪一种。
6. 浮点比较不写 `==`；用 `qFuzzyCompare` 或容差（如 `1e-6`）；`qreal` 用于 Qt 几何，拟合计算用 `double`。
7. 整数截断与溢出：`int` 转 `uint8_t` / `uint16_t` 用显式 `static_cast` 并按协议位宽截断；有符号 / 无符号比较先转同类型。
8. 布尔状态用 `bool`，多值状态用 `enum class`；不用 `int flag = 1 / 0` 表示开关。

---

## 8. 日志

日志是给现场排查用的，不是给开发者「证明代码跑到这里」用的。全项目统一成一套写法。

### 8.1 统一入口与级别

- 业务代码的唯一日志入口是 Qt 日志宏：`qDebug() / qInfo() / qWarning() / qCritical() / qFatal()`。它们由 `DrvLogQ` 的 `logger` 回调统一写入 glog（`drv_log_q.cpp`：`QtDebugMsg/QtInfoMsg → LOG(INFO)`、`QtWarningMsg → LOG(WARNING)`、`QtCriticalMsg → LOG(ERROR)`、`QtFatalMsg → LOG(FATAL) + abort`）并按级别弹提示窗。
- 禁止新增 `std::cout` / `printf`（存量 27 处）；禁止在业务代码直接调用 `LOG(...)`（`LOG()` 只出现在 `drv_log_q.cpp` 内部与底层初始化代码）。
- 级别语义：

| 级别 | 用在哪 |
| --- | --- |
| `qDebug()` | 开发调试、过程数据。Release 构建带 `QT_NO_DEBUG_OUTPUT` 会被剔除——**生产要保留的信息不得只打 `qDebug()`** |
| `qInfo()` | 正常关键流程节点：连接成功、开始 / 结束采集或拟合、入库成功、登录成功 |
| `qWarning()` | 可恢复失败：超时、未连接、校验不过、空数据、回退默认值、查重命中改更新 |
| `qCritical()` | 不可恢复错误：数据库打不开、配置加载失败、保存 / 导出失败 |
| `qFatal()` | 仅启动期无法继续的致命错误（记录后由 logger 终止程序） |

### 8.2 格式

`【类别】对象：内容`，一行说完一件事。类别固定七种：

| 类别 | 用在哪 |
| --- | --- |
| 【通信】 | 串口 / USB CDC 打开、关闭、被占用、设备拔出、握手 |
| 【采集】 | 开始 / 停止采样、数据帧异常、缓冲溢出 |
| 【拟合】 | 拟合开始、参数装载、结果判定、保存 / 查重 |
| 【数据库】 | 连接、查询、写入、同步失败 |
| 【界面】 | 页面加载、文件导出、主题切换、设置保存 |
| 【警告】 | 可恢复的失败（配合 `qWarning()`） |
| 【错误】 | 异常与不可恢复的故障（配合 `qCritical()`） |

```cpp
qInfo() << "【通信】串口：COM3 已打开";
qWarning() << "【拟合】曲线校准：拟合超时，已停止采集";
qCritical() << "【数据库】拟合入库：保存失败" << query.lastError().text();
qDebug() << "【采集】图像显示：收到像素点" << pixelCount;
```

「对象」填模块或页面短名（`串口`、`曲线校准`、`拟合入库`、`用户登录`），不用类名或方法名充当类别（禁止 `【AuiPageCalibration】`、`【slotsUpdatePlots】`）。

### 8.3 密度与内容

1. 只在关键节点打，正常路径一个动作最多两条：开始一条、结果一条。
2. 失败和异常必须有日志，并带上能定位的数值（端口号、波特率、表名、序列号、错误码、回读值）；这些原始值只进日志，不得回填到界面文案（见 9.8）。
3. 禁止高频与重复日志：循环体内不逐条打印；20Hz 刷新槽 / 采样回调不打印；同一状态变化只打一次；确需观察高频数据先限流（每 N 次或状态变化才打）。
4. 日志文本用中文、短句、不加句号；不打印整帧十六进制，除非解析失败需要定位，此时只打印失败的那一帧。
5. 每个业务文件的关键路径至少覆盖：连接 / 断开、关键命令失败、保存 / 导出结果；单文件 5~15 条为宜。纯绘制与算法类（`BuiCustomPlot`、拟合计算）不强制条数，绘制 / 采样循环内 0 条。
6. 日志代码不得改变时序：不在串口 / 网络回调里做字符串拼接以外的工作，不在高频回调里弹窗（`DrvLogQ` 每次写 glog 并 `FlushLogFiles`，高频调用会拖慢实时链路）。

---

## 9. 界面与交互

目标与 LG 第 9 章相同：新增功能区要像原本就长在界面里——不引入第 44 个令牌、不引入白名单外的字号 / 圆角。LMS 的界面基准是《LMS 上位机 UI 美化设计方案》v2.1（LDS 上位机「工业风 · 令牌化」），本章是该方案落到代码层的硬规则；两者冲突时以 UI 方案最新版为准。

### 9.1 分层与样式归属（强制：QSS → 令牌 → C++）

| 优先级 | 位置 | 装什么 | 判定 |
| --- | --- | --- | --- |
| 1 | `code/ui/meteral/qss/**/*.qss` | 静态外观：背景、边框、圆角、字号、字重、内边距、`:hover / :pressed / :disabled`、动态属性选择器（`[btnType=...]`、`[motorState=...]`、`[stateColor=...]`、`[isEnabled=...]`） | 能用 QSS 选择器表达的，一律写这里 |
| 2 | `code/ui/base_ui/style_cfg/bui_style_file.cpp` 的 `s_darkPalette / s_lightPalette` | 43 个主题令牌的唯一色值数据源（dark / light 成对） | 颜色值只允许出现在这两个调色板 |
| 3 | `code/ui/base_ui/**`、`code/ui/app_ui/**` 的 C++ | QSS 表达不了的：`QCustomPlot` 画笔与坐标轴、动态状态色、纯展示 `QLabel` 状态色、空态提示与几何、图表 / HTML 内容色、布局常数 | 值要算、要随状态或主题变、QSS 放不下才进 C++ |
| 4 | `code/app/**`、`code/drv/**`、`code/cfg/**` | 业务：数据库、串口、拟合、网络、报表 | 不写任何颜色、字体、样式与界面文案逻辑 |

判断口诀：**静态外观进 QSS；色值只进令牌；运行时才算、随状态变才进 C++ 控件代码；业务层不碰界面。**

- 禁止 QSS 写 `#RRGGBB` / `rgb()` / `rgba()` 字面量（门禁 G1；基线实测 41 个 QSS、0 处硬编码色）。
- 禁止 C++ 硬编码色（`QColor("#2F81D6")`、`QColor(47, 129, 214)`）；基础层白名单（`bui_style_file.cpp`、`bui_base_color.h`、`bui_custom_plot*.cpp` 等）之外的页面代码按 G7 清零。
- 禁止页面 QSS 写顶层裸选择器（`QLabel {`、`QPushButton {`、`AuiPageXxx *`）与页内 `QMessageBox` 覆盖（门禁 G6）；公共默认长相写在 `bui_common.qss`。
- 业务层不得 include 界面头：`code/app/**` 新增代码禁止 `#include "aui_*"` / `"bui_*"`（存量 `app_test_control`、`app_communication` 等直接引用页面 / 状态栏属历史债，改到时解耦）；UI 层不得写 SQL、串口收发与拟合算法。
- 页面类只做展示、交互与信号连接；纯展示容器与文案可改，功能按钮、交互流程、页面入口位置不许删改（见 UI 方案 §1.2）。

### 9.2 主题令牌（43 个，dark / light 成对）

- 唯一数据源：`bui_style_file.cpp` 的 `s_darkPalette`、`s_lightPalette`（各 43 键，键集合必须完全一致）；QSS 只写 `@token@`，C++ 只写 `BuiStyleFile::resolveTokens("@token@")`。基线实测：43 个令牌、35 个在 QSS 中被引用、未定义令牌 0 处。
- 令牌分组（名字固定，不新增第 44 个）：
  - 背景：`bg-base` `bg-panel` `bg-elevated` `bg-input` `bg-titlebar` `bg-hover`
  - 边框：`border` `border-strong`
  - 文本：`fg` `fg-secondary` `fg-disabled` `fg-inverse`
  - 强调：`accent` `accent-hover` `accent-pressed` `accent-fg`
  - 表格 / 选中：`selection` `hover-row` `grid-line` `scrollbar` `scrollbar-hover`
  - 状态：`success` `warning` `warning-fg` `error` `success-bg` `warning-bg` `error-bg`
  - 窗口：`close-hover`
  - 图标：`icon-arrow-up` `icon-arrow-down` `icon-expand-right` `icon-expand-more`
  - LMS 扩展 10 个：`chart-1` … `chart-6`、`shadow`、`success-text`、`warning-text`、`error-text`
- 用色语义：`accent` = 主操作 / 强调 / 当前页 / 选中条；`success` = 已连接 / 已使能 / 合格；`warning` = 未就绪 / 相对运动 / 过渡；`error` = 断开 / 报警 / 不合格；`*-text` 只用于小字号文字与细描边，实底 / 状态块 / 图表仍用 `success / warning / error`；没有 `info` / `glow` / 分类色。
- 新增 / 改名令牌必须同时改：`s_darkPalette`、`s_lightPalette`、QSS 与 cpp 全部引用、UI 方案令牌表——只改一处视为破坏契约（旧令牌已删，见 G8）。

### 9.3 QSS 书写与交互状态

- 选择器：页面 QSS 从页面根节点（如 `AuiPageCalibration { color: @fg@; }`）向下写具体控件 / 属性选择器；公共默认长相写在 `bui_common.qss`，页面只写差异。
- 字号白名单：`{11,12,13,14,15,16,17,18,20,22,24,26,28}px`，禁止 `pt` 单位；圆角白名单：`{0,4px,5px,6px,8px,10px,22px}`（及 `4px 4px 0 0`）；字体族只用 3 套（微软雅黑 UI / Consolas 数据 / Roboto 数值），中文不得用 Consolas（门禁 G3–G5）。
- **`:pressed` 硬规则 P1–P6**（摘自 UI 方案 v2.1 §2.8，原文为准）：
  - **P1 可点即反馈**：`QPushButton`、`QToolButton`、`BuiToolButton`、`QCheckBox / QRadioButton` 及其 `::indicator`、`QComboBox::drop-down`、`QHeaderView::section`、图表工具条按钮都必须有 `:pressed` 规则，相对常态与 hover 都有可见变化。
  - **P2 反色序**：按下只能更暗 / 更实 / 凹下去（accent 实底：常态 `@accent@` → hover `@accent-hover@` → pressed `@accent-pressed@`）；禁止 pressed 与 hover 或常态同色。
  - **P3 只用 43 个令牌**：不新增 pressed 专属令牌；浅底 / 透明按钮用 `@selection@`；语义实底按下切 `@*-bg@` 淡底 + 语义字 + 1px 语义边。
  - **P4 1px 下沉**：padding 自然撑开的按钮 pressed 写 `padding-top +1px`、`padding-bottom -1px`（总高不变，如 `padding:8px 16px` → `padding:9px 16px 7px 16px`）；固定尺寸按钮（标题栏 40×30、图表工具条 25×25、返回按钮 80×25、报告 / 选择弹窗 25 高）只变色不位移。
  - **P5 状态按钮禁止内联 `setStyleSheet`**：状态色走动态属性 + QSS（`motorState`、`isEnabled`、`isReady`、`stateColor`、`btnType`）；属性变化后 `style()->unpolish(q)` + `style()->polish(q)`，并且只在值变化时触发。`setStyleSheet` 只允许纯展示 `QLabel`（如 `#fittingInfoShowStatus`）。
  - **P6 特异性对齐**：`:pressed` 必须与常态 / hover 规则同前缀、同特异性（常态写 `AuiPageMotorControl QPushButton[objectName*="Back"]`，pressed 也写同前缀 `[objectName*="Back"]:pressed`），并放在同文件 hover 规则之后。

### 9.4 主题热切换与刷新边界

- `BuiStyleFile::setTheme()` 只重载已登记控件的 QSS；C++ 里已构造的 `QPen / QColor / QBrush`、内联样式、HTML 不会自动刷新 → 在构造时 `BuiStyleFile::addThemeListener(this, [this]() { ... })` 注册回调，回调里重解析令牌并刷新（`applyThemeTokens()`、`applyGraphTheme()`、`applyPlotTheme()`）；context 传 `this`，对象销毁后自动清理。
- 不得在主题回调之外另造刷新机制；不得在 `paintEvent` 或高频槽里调用 `resolveTokens()`。
- `loadStyleFile(qss, widget, ...)` 一个控件只能登记 1 份 QSS（`m_stylefileNames` 是单值 `QMap<QWidget *, QString>`）：`bui_common.qss` 只挂 `BuiToolPage`（`aui_page.cpp`），不得对已登记标题栏 QSS 的主窗体重复登记；新增 QSS 必须加入 `meteral.qrc`，否则 `:/qss/...` 加载失败。

### 9.5 刷新与性能

- 20Hz 级刷新槽（曲线校准、精度测试）内禁止：`setStyleSheet`、`resolveTokens`、`unpolish + polish`、构造 `QColor / QPen / QBrush`、读取 QSS 字符串；颜色在构造或主题回调时缓存为成员。
- 值不变不重绘、不 `setText`；空数据不触发刷新。
- 美化只改令牌与 QSS，不得复杂化或拖慢实时链路。

### 9.6 布局与控件

- 优先复用现有容器 `objectName`；新增纯展示容器时在实施记录写明新增容器与父级；不删控件、不改交互流程。
- 布局常数集中写在页面构造的布局对象上（如 `mainLayout->setContentsMargins(16, 16, 16, 16); mainLayout->setSpacing(12);`），不逐控件用 `setStyleSheet` 调间距。
- 依赖尺寸的元素（空态提示、图表子控件）用 `eventFilter` 监听 `QEvent::Resize` 重算居中（如 `updateEmptyHintGeometry()`），不在构造时算一次；覆盖在图表上的纯展示提示设 `Qt::WA_TransparentForMouseEvents`。
- 空数据 / 未连接必须有明确空态或禁用态（空态文案如「暂无数据，点击「启动」开始采集」），不得留白或显示 0；`QFrame` 自绘背景需 `setAttribute(Qt::WA_StyledBackground, true)`。
- 文案中文短句、无装饰性英文；只保留 mm、ms、% 等通用单位与技术参数；失败提示写「原因 + 下一步」，不写「操作失败，请重试」。
- 自绘 / 图表控件只暴露最小状态入口，`paintEvent` 内不做耗时计算、不解析样式表；曲线色只用 `chart-1` … `chart-6` 扩展令牌 + 语义色，不新增曲线色。

### 9.7 视觉验收

1. `cmake --build build-qt -j 16` 0 错；启动 `bin/LMS_Production_System.exe` 无新增启动报错。
2. 每页深色 + 浅色实机截图（2560×1600 @125% DPI），与 LDS 对应页同主题并排对照（令牌、组件形态、字号、圆角）。
3. 每页至少 3 张 pressed 截图（主按钮 / 侧栏或图表工具条 / 分段、复选框、下拉箭头），与常态并排能看出变化——看不出差异不通过。
4. 不重启切换深浅主题 + 重启各验一次；含图表 / HTML / 内联色的页面必须验证主题切换后同步刷新。
5. 20Hz 页面刷新间隔与 CPU 占用对比改动前无明显劣化。
6. 页面截图清单与实施验收细则见《LMS 上位机 UI 美化设计方案》§7。

### 9.8 信息暴露边界（生产界面）

- 界面只显示用户能理解的对象、状态和下一步动作；命令字、寄存器地址、`ACK` / `NAK`、帧头帧尾、状态码、原始报文不得进入可见 UI（按钮文字、状态块、Tooltip、空态、错误提示、确认框）。
- 原始协议值只允许出现在源码常量、注释、调试日志与测试报告；不得通过字符串拼接进入 `setText()` / `setStyleSheet()` / `QMessageBox` 文案。
- 状态码与界面文案分离：`describeXxxStatus(status)` 只返回中文原因，原始 `status` 只进 `qWarning()` / `qCritical()` 日志；界面只显示「原因 + 下一步」。
- 生产界面不提供「工程模式 / 调试面板」展示报文；需要诊断时写日志文件或调试器输出。
- 评审 / 验收：对 `code/ui/app_ui/**` 的界面文案搜索 `0x`、`ACK`、`NAK`、`SOH`、`ETX`、`XOR`，生产界面应无命中；日志中的命中需确认不属于 UI 路径。

---

## 10. 自动校验

`.clang-format` 已配置：4 空格缩进、禁止 Tab、控制语句与函数大括号换行（`BreakBeforeBraces: Custom`：`AfterControlStatement: Always`、`AfterFunction: true`、`BeforeElse: true`、`AfterCaseLabel: true`）、`case` 标签缩进、连续赋值 / 声明 / 宏对齐、二元运算符前置换行（`BreakBeforeBinaryOperators: All`）、指针右对齐（`PointerAlignment: Right`）、行尾注释 3 空格且对齐（`SpacesBeforeTrailingComments: 3`、`AlignTrailingComments: true`）、禁止单行 `if` / 循环 / 短块（`AllowShortIfStatementsOnASingleLine: Never`）、`IncludeBlocks: Merge`、`SortIncludes: CaseSensitive`。

以下各项 `.clang-format` 表达不了，靠评审与脚本把关：行宽 140 软上限（`ColumnLimit: 0` 未启强制）、连续空行 ≤ 1（`MaxEmptyLinesToKeep: 2`）、成员 `m_` / 静态 `s_` 前缀、`@param` 与签名一致、注释覆盖、QSS 门禁 G1–G10、信息暴露边界。

| 场景 | 命令 |
| --- | --- |
| 格式化单文件（不动逻辑） | `clang-format -i code\ui\app_ui\page\page_calibration\aui_page_calibration.cpp`（根目录 `.clang-format`） |
| 编译（0 错） | `cmake --build build-qt -j 16`（或 `cmake --build --preset qt-6.11.1-mingw-debug`，预设见 `CMakePresets.json`） |
| 检查行尾 | `git ls-files --eol code/app code/drv code/ui code/cfg`：文本文件应为 `i/lf w/crlf` |
| QSS 颜色字面量（G1） | `rg -n "#[0-9A-Fa-f]{3,8}\b\|rgba?\(" code/ui/meteral/qss` → 0 命中（剔除注释） |
| QSS 令牌引用（G2） | 提取 QSS 全部 `@token@` 与 `s_darkPalette` / `s_lightPalette` 键集合比对：未定义 0、双主题键一致、令牌总数 43 |
| 旧令牌残留（G8） | 已删旧令牌 `fg-muted` `status-bg` `*-tint` `border-focus` `bg-active` `bg-disabled` `info` `info-tint` `info-text` `glow` `accent-tint` `hover-tint` `cat-*` `status-sep` `success-fg` `error-fg` `success-hover` `warning-hover` `error-hover`在 `code/ui` 与 QSS 中 0 命中 |
| 按钮内联样式（G10） | `rg -n "setStyleSheet" code/ui/app_ui` → 只允许纯展示 `QLabel` 白名单；按钮 / 可点控件变量 0 命中 |
| 页面硬编码色（G7） | `rg -n "QColor\(\s*[\"\d]" code/ui/app_ui` → 0 命中（基础层白名单除外） |
| 协议码泄漏（9.8） | `rg -n "0x[0-9A-Fa-f]\|ACK\|NAK\|SOH\|ETX\|XOR" code/ui/app_ui --glob "*.cpp"` → 界面文案无命中 |
| 禁用写法 | `rg -n "\bNULL\b\|using namespace\|\bSIGNAL\(\|\bSLOT\(" code/app code/drv code/ui code/cfg` → 新增代码 0 命中 |
| 日志入口 | `rg -n "std::cout\|printf\(" code/app code/drv code/ui` → 新增代码 0 命中 |

> `rg` 不可用时用 PowerShell `Select-String` 等价替换。G1–G10 编号与检查细则见《LMS 上位机 UI 美化设计方案》§7.2。提交前跑一遍相关项，非 0 不提交。

---

## 附录 A　速查对照表

| 不推荐 | 推荐 |
| --- | --- |
| `int *p = NULL;` | `int *p = nullptr;` |
| `if (!isConnected) { ... }` | `if (isConnected == false) { ... }` |
| `if (!this->chartErr) { return; }` | `if (this->chartErr == nullptr) { return; }` |
| `int v = raw >= 0x8000 ? raw - 65536 : raw;` | `int v = raw;` + `if (raw >= 0x8000) { v = raw - 65536; }` |
| `for (int i = 0; i < n; ++i) sum += a[i];` | `for (int i = 0; i < n; ++i) { sum += a[i]; }` |
| `#define MAX_RETRY 3` | `constexpr int MAX_RETRY_COUNT = 3;` |
| `auto count = 0;` | `int count = 0;` |
| `private: QString _commName;` | `QString m_commName;`（新代码） |
| `slotsUpdatePlots()` | `slotUpdatePlots()`（新代码） |
| `enum DataType { TYPE_A };` | `enum class DataType { TYPE_A };` |
| `connect(btn, SIGNAL(clicked()), this, SLOT(onClicked()));` | `connect(btn, &QPushButton::clicked, this, &Class::onClicked);` |
| `std::cout << "..." << std::endl;` | `qInfo() << "【通信】串口：COM3 已打开";` |
| `QLabel *p = new QLabel("提示");` | `QLabel *p = new QLabel("提示", this);` |
| `background-color: #14171B;` | `background-color: @bg-base@;` |
| `font-size: 10pt;` | `font-size: 13px;` |
| `border-radius: 10;` | `border-radius: 10px;` |
| `QColor("#2F81D6")` | `QColor(BuiStyleFile::resolveTokens("@accent@"))` |
| `buttonMotorEN->setStyleSheet(ENABLED_STYLE);` | `setProperty("motorState", ...)` + `unpolish/polish`（P5） |
| `// 波形请求固定报文、解密密钥`（一条盖多个字段） | 每个字段各写一条 `///< 一句话` |
| `// 修改说明` 放在函数定义上方（无 Doxygen） | `/** @brief ... @param ... @return ... @author ... */` |
| `.h` 函数声明处写 `/** @brief ... @param ... */` 完整块 | `.h` 函数声明只写一句 `//` 说明函数用途，完整 Doxygen 块写在 `.cpp` 定义上方 |

---

## 附录 B　版本沿革与存量整改

### 版本沿革

- **v1.1（2026-12-26）**：按用户纠正调整文件头、`.h` 函数注释与本地函数区段规则：① 文件头保持原样——不改 `@version` 行，原文件头没有的 `@par 功能说明:` / `@par 日志:` 区块不新建、不追加更新日志表格行；② `.h` 函数声明只写一句话注释说明函数是干什么的（`// ...`），不写 `@brief` / `@param` / `@return` / `@author` 的完整 Doxygen 块（完整块只写在 `.cpp` 定义上方）；③ `.cpp` 文件级 `static` 辅助函数放在 `/* 本地函数 --- */` 区段，不放 `/* 头文件 --- */` 区段。
- **v1.0（2026-12-24）**：首版。参照 `LG_Production_System` 代码规范 v2.7 的章节骨架（总则 / 命名 / 注释 / 语句块 / 方法 / 类型 / 数值 / 日志 / 界面与交互 / 自动校验），按 LMS 的 Qt 6.11.1 + C++17 + CMake 技术栈改写：文件头改 LMS 现有 Doxygen 模板；命名沿用 LMS 模块前缀（`app_` / `drv_` / `bui_` / `aui_` / `cfg_`）与 Qt 驼峰习惯；界面章节对齐《LMS 上位机 UI 美化设计方案》v2.1（43 令牌、`:pressed` P1–P6、G1–G10 门禁）；日志章节对齐 `DrvLogQ → glog` 链路；自动校验以仓库根 `.clang-format` 为自动格式化版，另列 `rg` / `Select-String` 门禁命令。与 LG 的逐条差异见附录 C。

### 存量基线（2026-12-24 实测，`faeture/LZL-重构UI` @ `f803163`）

> 以下数据是写规范时实测的基线，供后续专项整改对照；**不要求一次改完存量**，原则是「新增从严、改到哪清到哪」。

| 项 | 实测 | 处置 |
| --- | --- | --- |
| 手写源文件 | 235 个 `.h` / `.cpp`（`code/app`、`code/drv`、`code/ui`、`code/cfg`；不含 `code/lib`、`code/dbg`、`meteral`） | 新文件按本规范 |
| 文件编码 / 行尾 | 235 个全部 CRLF；228 无 BOM、7 带 BOM | 统一 UTF-8 无 BOM，改到的带 BOM 文件顺手去除 |
| 文件头 | `@author` 235、`@date` 233、`@brief` 180、`@version` 134 | 既有文件头保持原样：不主动补 `@brief` / 不改 `@version`、不新建 `@par` 区块 |
| 分段折叠 | 211 个文件使用 `#pragma region` | 保留并沿用分段注释，不新增空 region |
| 空指针写法 | `NULL` 43 处、`nullptr` 415 处 | 新代码 0 处 `NULL`；改到的文件顺手替换 |
| `using namespace` | 3 处（含 1 处 `using namespace std`） | 改到时移除 |
| `auto` | 849 处声明 | 存量不动；新代码按 6.2 从严 |
| `enum class` | 10 处（`FittingState`、`StateColor` 等） | 新枚举一律 `enum class` |
| 信号槽连接 | `connect(` 320 处，`SIGNAL()` / `SLOT()` 0 处 | 保持函数指针语法 |
| 日志 | `qDebug` 750、`qWarning` 268、`qCritical` 65、`qInfo` 31、`qFatal` 3；`std::cout` / `printf` 27 处 | 按第 8 章分级与格式；新增禁 `cout` / `printf` |
| 令牌 / QSS | 43 个令牌（dark / light 各 43）、41 个 QSS、QSS 硬编码色 0 处、未定义令牌 0 处、QSS 引用 35 个令牌 | 由 G1 / G2 / G8 门禁守住 |
| 分层与内联样式 | `code/app/**` 仍 include `aui_*` / `bui_*` 头（历史耦合）；`aui_page_calibration.cpp` 的 `#buttonMotorEN` 等仍用内联 `setStyleSheet` | 按 UI 方案 §5 回正清单逐页清零（G10）；不在美化 commit 外顺手改业务 |

### 整改顺序建议

1. 先用第 10 节命令跑一遍基线（G1–G10 + 禁用写法）留档。
2. 每页 UI 回正时同步清 `setStyleSheet` / 硬编码色（与 UI 方案同 commit，不改业务）。
3. 业务文件改到哪个函数，就补该函数的 Doxygen 块、`nullptr`、`m_` 前缀等就近规则；不做一次性全库重排 `clang-format` 之外的机械改造。
4. 每次批量替换前先干跑输出「文件 : 命中数」清单（1.2）。

---

## 附录 C　与 LG 规范 v2.7 的对应与差异

| LG_Production_System 规范 v2.7 | LMS_Production_System 规范 v1.1 | 说明 |
| --- | --- | --- |
| 1.1.1 文件头 `/*` + `@file / @brief / @author / @date / @version / @attention` | 同字段，模板改 `/** ... */` | `@author` 由「固定李兆龙」改为「文件创建者不变、函数级新增写实际作者」；既有文件头保持原样：`@version` 不主动改、不新建 `@par 功能说明 / @par 日志` 区块 |
| UTF-8 带 BOM、仓库 LF / 工作区 CRLF | UTF-8 无 BOM、仓库 LF / 工作区 CRLF | LMS 存量 228 / 235 无 BOM；行尾策略同为 `.gitattributes` 管理 |
| C# 禁用 `#region` | `#pragma region` 沿用 | LMS 存量分段折叠习惯；region 名与分段注释一致 |
| C# PascalCase 成员、禁下划线前缀 | 类型大驼峰 + 模块前缀；方法小驼峰；成员 `m_`、静态 `s_` | 按 Qt / C++ 与 LMS 存量惯例 |
| 4.2 布尔一律 `== true` / `== false` | 布尔变量相同；指针判空用 `== nullptr` / `!= nullptr` | C++ 空指针惯例，不写 `!ptr` |
| 4.4 禁三目 / `??` / `?.` / switch 表达式 | 禁三目 `?:`；C++ 无空合并语法 | 其他紧凑语法不适用 |
| 5.5 `async / await`、禁 `.Result` | Qt 信号槽 + `QMetaObject::invokeMethod` 排队连接 | 跨线程回调统一回 UI 线程 |
| 6 禁止 `var` | 限 `auto`：基础类型显式，`auto` 只留给 `new` 指针 / 迭代器 / lambda / 冗长模板类型 | 兼顾 LMS 现有 `auto layout = new ...` 写法 |
| 7 常量全部内联 + `//` 注释 | 单处数值内联 + `//`；多处同一含义提 `constexpr`；禁数值 `#define` | C++ 多文件共享常量需要单一来源 |
| 8 `Console.WriteLine`，`【类别】对象：内容` | `qDebug / qInfo / qWarning / qCritical / qFatal` + 相同格式，经 `DrvLogQ` 写 glog | 级别语义与密度规则对齐；Release 会剔除 `qDebug` |
| 9.1 Designer → 控件 → Skin 三级 | QSS → 令牌 → C++ 控件代码（业务层不碰界面） | LMS 无 WinForms 设计器；令牌层是 LMS 独有的第二级 |
| 9.2–9.5 卡片令牌 / 控件样式 | 43 个令牌、字体 / 圆角白名单、`:pressed` P1–P6 | 以《LMS 上位机 UI 美化设计方案》v2.1 为准 |
| 9.8 生产界面信息暴露边界 | 同：禁协议码 / 状态码 / 原始报文进界面 | 原始值只进日志 |
| 10 `dotnet format` / `.editorconfig` | `.clang-format` + `rg` / `Select-String` 门禁 | 自动格式化 + 人工 / 脚本门禁 |