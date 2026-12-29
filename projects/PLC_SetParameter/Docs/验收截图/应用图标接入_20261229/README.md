# 应用图标接入验收截图（2026-12-29）

> 对象：`PLC_SetParameter` 接入应用图标（项目提交 `bc8395d`）后的实机验收记录；环境 150% DPI（`DeviceDpi = 144`）、屏幕 2560×1600，DPI-aware 截屏。

## 截图（2 张）

| 文件 | 说明 |
| --- | --- |
| `任务栏_150DPI.png` | Win11 任务栏整条实拍（2560×90）：居中图标组末尾为 `PLC_SetParameter` 新图标，带运行下划线 |
| `任务栏图标_局部放大.png` | 任务栏局部 3× 最近邻放大（1080×270）：深色圆角底板 + 冷青刻度环 + 四向准星刻度 + 45° 指针 + 中心点 |

## 核对数据（实测）

- `dotnet build PLC_SetParameter.slnx -c Debug`：0 警告 0 错误；`Tools/SelfTest`：通过 82 项、失败 0 项。
- 编译产物 exe `PrivateExtractIcons`：16 / 20 / 24 / 32 / 40 / 48 / 64 / 96 / 128 / 256 共 10 档全部可提取，返回尺寸与请求一致。
- 主窗体 `WM_GETICON`：`ICON_SMALL` = 24×24、`ICON_BIG` = 48×48（150% DPI 下 `16×dpi/96` 与 `32×dpi/96` 的 ICO 选用帧）。
- 运行期：主窗体与 `LocalNetworkSettings_Form` 弹窗正常显示、进程响应正常，无异常退出。