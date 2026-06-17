# RFID 考勤系统 — Qt 上位机

基于 Qt 5.15 的 RFID 员工考勤管理桌面应用，通过 USB-TTL 串口接收 STM32 + RC522 读卡器的刷卡数据，实现打卡记录、人员管理、数据统计等功能。

> 本仓库仅包含 Qt 上位机源码。STM32 固件、硬件接线、ESP8266/MQTT 相关内容请参考主仓库：[RFID-RC522-STM32F103ZET6-ESP8266](https://github.com/aichijuzi3209520851-lang/RFID-RC522-STM32F103ZET6-ESP8266)

## 功能特性

- **实时监控** — 选择 COM 口连接串口，实时显示刷卡 UID、员工信息和打卡结果
- **打卡记录** — 按日期、部门、关键字筛选查询历史打卡记录
- **人员管理** — 员工增删改查，RFID 卡号绑定（支持"绑定最近刷卡"快速绑定）
- **数据统计** — 每日出勤汇总、7 日出勤柱状图、迟到员工排行
- **系统设置** — 配置上下班时间（迟到判定阈值）
- **ThingsCloud 上传** — 通过 ESP8266 AT 指令上报打卡数据到 ThingsCloud MQTT 平台

## 环境要求

- Windows 10/11
- Qt 5.15.2（MinGW 8.1.0, 32-bit）
- Qt 模块：`core gui widgets multimedia multimediawidgets serialport`

## 构建

```bat
cd /d <项目路径>
set PATH=C:\Qt\Tools\mingw810_32\bin;C:\Qt\5.15.2\mingw81_32\bin;%PATH%
C:\Qt\5.15.2\mingw81_32\bin\qmake.exe RFID.pro
C:\Qt\Tools\mingw810_32\bin\mingw32-make.exe -j4
```

输出：`release/RFID.exe`

### Qt Creator 构建

1. 打开 Qt Creator → 打开文件/项目 → 选择 `RFID.pro`
2. 配置套件（Kit）选择 **MinGW 32-bit**
3. Ctrl+B 构建，Ctrl+R 运行

## 使用流程

1. 将 STM32 通过 USB-TTL 连接到电脑（串口参数 `115200 8N1`）
2. 启动 `release/RFID.exe`
3. 在"实时监控"页面点击"刷新"，选择对应的 COM 口，点击"连接"
4. 刷 RFID 卡，页面显示刷卡 UID 及员工信息
5. 如果显示"未登记卡"，到"人员管理"页面选择员工，点击"绑定最近刷卡"，保存后再次刷卡即可识别

## 串口协议

上位机通过串口接收 STM32 发送的文本行，仅处理以下格式：

```
CARD,<8位十六进制UID>
```

例如：`CARD,33EB4D05`

其他行（`SYS,BOOT`、`WIFI,OK`、`CARD,REMOVED` 等）仅显示在原始日志区，不生成打卡记录。

## 项目结构

```
├── main.cpp                 # 入口，创建 MainWindow
├── mainwindow.*             # 主窗口（无边框，组合 TitleBar + Sidebar + 5 页面）
├── titlebar.*               # 自定义标题栏（拖动、最小化、关闭）
├── sidebar.*                # 侧边栏导航
├── pagerealtime.*           # 实时监控页面（串口连接、刷卡显示、原始日志）
├── pagerecord.*             # 打卡记录查询页面（分页、日期/部门/关键字筛选）
├── pageemployee.*           # 人员管理页面（CRUD、卡号绑定）
├── pagestats.*              # 数据统计页面（汇总卡片、7 日柱状图、迟到排行）
├── pagesettings.*           # 系统设置页面（上下班时间配置）
├── mockdata.*               # 数据层（单例，JSON 文件持久化，员工 + 打卡记录）
├── hardwareserial.*         # 串口通信（QSerialPort 封装，CARD,<UID> 解析）
├── thingscloud.*            # ThingsCloud MQTT 上传（打卡记录、员工列表）
├── chartwidget.*            # 自定义柱状图组件（QPainter 绘制）
├── cameradialog.*           # 摄像头拍照对话框（员工头像采集）
├── registrationdialog.*     # 新员工注册对话框（未登记卡触发）
├── style.qss                # 全局样式表（深色主题，青色强调色）
├── res.qrc                  # Qt 资源文件
└── RFID.pro                 # qmake 工程文件
```

## 数据持久化

员工信息和打卡记录以 JSON 格式存储在 `QStandardPaths::AppDataLocation`。首次运行时自动生成 5 名示例员工，后续启动自动加载已保存的数据。

## 界面主题

深色科技风设计，全局通过 `style.qss` 统一管理：

| 元素 | 色值 |
| --- | --- |
| 背景色 | `#0f172a`（深海军蓝） |
| 卡片表面 | `#1e293b` |
| 强调色 | `#06b6d4`（青色） |
| 正常状态 | `#22c55e`（绿） |
| 迟到状态 | `#f59e0b`（橙） |
| 异常状态 | `#ef4444`（红） |

窗口采用无边框设计，配合自定义可拖拽标题栏。
