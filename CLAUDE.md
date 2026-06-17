# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

RFID 考勤系统 (Employee Attendance System) with three subsystems:
- **Qt 5.15 Desktop App** (primary, in project root) — attendance management UI
- **STM32F103ZET6 Firmware** (Keil uVision) — RC522 RFID reader + ESP8266 MQTT + OLED
- **WeChat Mini Program** (in `rfid/`) — Tencent CloudBase companion app

## Build Commands

### Qt Desktop App (Windows, MinGW 32-bit)

```bat
cd /d D:\B\RFID\4-1
set PATH=C:\Qt\Tools\mingw810_32\bin;C:\Qt\5.15.2\mingw81_32\bin;%PATH%
C:\Qt\5.15.2\mingw81_32\bin\qmake.exe RFID.pro
C:\Qt\Tools\mingw810_32\bin\mingw32-make.exe -j4
```

Output: `release/RFID.exe`

### STM32 Firmware

Open `Project.uvprojx` in Keil uVision 5, build/flash. Target: STM32F103ZE, ARMCC V5.

## Architecture

```
STM32 (RC522/ESP8266/OLED)  --->  USB-TTL (115200 8N1)  --->  Qt Desktop App
                                        |
                                  MQTT via ESP8266  --->  ThingsCloud broker
```

### Serial Protocol (Firmware → Qt)

Line-based text. Qt app only processes lines matching `CARD,<8-hex-UID>`. Other lines (`SYS,BOOT`, `WIFI,JOINING`, `CARD,REMOVED`, etc.) are shown in raw log only. Firmware deduplicates by printing `CARD,<UID>` once per card placement; removal detected after 5 consecutive failed reads (50ms poll interval).

### Qt App Architecture

- **`MockData`** — singleton in-memory data store with JSON file persistence (`saveToFile`/`loadFromFile` via `QStandardPaths::AppDataLocation`). Despite its name, this is the real data layer. Holds employees + attendance records + configurable work start/end times.
- **`MainWindow`** — frameless window composing `TitleBar` + `Sidebar` + 4-page `QStackedWidget`
- **`PageRealtime`** — COM port selector, card display, swipe table, raw log. Emits `recordsChanged()` signal.
- **`PageRecord`** — paginated attendance record query with date/department/keyword filters
- **`PageEmployee`** — CRUD + RFID card binding ("bind last scanned" workflow)
- **`PageStats`** — summary cards, 7-day bar chart (`ChartWidget`), late-employee ranking
- **`HardWareSerial`** — `QSerialPort` wrapper, parses `CARD,<UID>` lines via regex, emits `cardScanned(QString)`
- **`ThingsCloud`** — MQTT cloud integration; receives a `HardwareSerial` reference and uploads attendance records/employee lists as JSON via ESP8266 AT commands
- **`PageSettings`** — configures work start/end times (persisted via `MockData::saveToFile`)
- **`RegistrationDialog`** — modal dialog for inline employee registration when an unregistered card is swiped
- **`ChartWidget`** — custom `paintEvent`-drawn bar chart used by `PageStats`

Cross-page sync: `PageRealtime::recordsChanged()` → `PageRecord::refreshRecords()` + `PageStats::refreshStats()`, wired in `MainWindow`.

### Attendance Logic

Late threshold: 9:00 AM. Before/at 9:00 → Normal; after → Late. Unknown card UID → Unregistered.

### UI Styling

Single `style.qss` stylesheet (dark slate/cyan theme, base `#0f172a`, accent `#06b6d4`). Button variants use object names: `#primaryBtn`, `#dangerBtn`, `#successBtn`.

## Key Conventions

- All Qt source files are in the project root (not in a subdirectory).
- Employee photos are captured via `CameraDialog` using `QCamera`/`QCameraImageCapture`.
- The `qt/` directory is an older copy of the Qt project — modify root-level source files only.
- STM32 drivers are in `Hardware/`, standard peripheral library in `Library/`, startup/system in `Start/`, delay utilities in `System/`.
- Code comments are in Chinese.
- Data persistence: `MockData` writes JSON to `QStandardPaths::AppDataLocation`. On first launch (no saved file), 5 sample employees are generated. Subsequent launches load the saved file.
