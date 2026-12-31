# 弹窗设计器重构验收截图（2026-12-29）

> 对象：`PLC_SetParameter` 的 6 个弹窗（`MessageForm` / `RunningRejectForm` / `ConfirmWriteForm` / `RestoreNetworkSettingsForm` / `ConnectionSettingsForm` / `LocalNetworkSettingsForm`）由「薄壳 Form + View 基类自绘」重构为与主窗体 `AxisParameterForm` 一致的标准 WinForms 设计器结构后的验收记录。

## 结构结论

- 6 个窗体的 `.Designer.cs` 与主窗体同构：声明界面块控件（`ModalHeaderView` / `ModalFooterView` / 各 `XxxBodyView` 等）并在 `InitializeComponent` 中 `Controls.Add`。
- 窗体自身逻辑（事件、状态切换、公共 API）仍在 `Forms\XxxForm.cs`，不进入 `Designer.cs`。
- `ModalViewBase` 只保留窗口壳（圆角底座绘制、DPI 缩放、居中、Esc 关闭），界面完全由设计器声明的子控件绘制。

## 截图清单（27 张）

### 运行期（150% DPI，实机编译可执行文件）

| 分类 | 文件 | 说明 |
| --- | --- | --- |
| 主窗体 | `主窗体_运行.png` | 重构后主窗体，无回归 |
| 通用消息 | `通用消息.png` | `MessageForm` 运行态 |
| 运行中拒绝 | `运行中拒绝.png` | `RunningRejectForm` 运行态 |
| 确认写入 | `确认写入.png` | `ConfirmWriteForm` 运行态 |
| 恢复网络设置 | `恢复网络设置.png` | `RestoreNetworkSettingsForm` 运行态 |
| 连接设置 | `连接设置_默认.png` / `连接设置_诊断展开.png` / `连接设置_测试结果.png` | `ConnectionSettingsForm` 3 态 |
| 本机网络设置 | `本机网络设置_默认.png` / `_地址校验.png` / `_多网卡提示.png` / `_多网卡下拉.png` / `_应用中.png` / `_已连接.png` / `_不可达.png` / `_设置失败.png` / `_冲突回退.png` / `_需要管理员.png` | `LocalNetworkSettingsForm` 10 态 |
| 宿主流程 | `宿主_连接设置.png` / `宿主_连接设置_展开.png` / `宿主_本机网络设置.png` | 真实 `AxisParameterForm` 打开连接设置、展开诊断、切到本机网络设置 |

### 设计器预览（96 DPI 设计面渲染）

| 文件 | 设计尺寸 | 设计器声明控件数 |
| --- | --- | --- |
| `设计器预览_通用消息.png` | 540×430 | 3（Header / Body / Footer） |
| `设计器预览_运行中拒绝.png` | 520×286 | 3 |
| `设计器预览_确认写入.png` | 620×392 | 3 |
| `设计器预览_恢复网络设置.png` | 560×416 | 3 |
| `设计器预览_连接设置.png` | 880×520 | 7 |
| `设计器预览_本机网络设置.png` | 780×600 | 9 |

> 设计器预览由各窗体 `.Designer.cs` 的 `InitializeComponent` 原样生成设计面代理，在非 DPI 感知（96 DPI）下渲染，对应 VS 设计器「非 DPI 感知模式」的显示效果；本机未打开 VS GUI 逐窗体点选核对。

## 自动检查

- `dotnet build`：主工程 0 警告 0 错误。
- `Tools\SelfTest`：81 项全部通过。