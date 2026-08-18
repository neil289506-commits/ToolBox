# Qt Toolbox

Qt Toolbox 是一個以 Qt 6 為基礎的工具箱應用程式，採用無邊框視窗、毛玻璃效果與 Fluent 風格設計。

## 功能特色

- 無邊框視窗設計
- 毛玻璃/霧面透明效果
- macOS 風格三色控制點（紅 / 黃 / 綠）
- Fluent 深色面板與圓角 UI
- 載入動畫與啟動過渡
- 群組與應用程式管理

## 需求

- Windows 10/11
- CMake 3.21+
- Qt 6.5+
- Visual Studio 2022 / MSVC

## 編譯方式

1. 先開啟終端機，進入專案根目錄：

   ```powershell
   cd D:\Neil\Projects\C++\ToolBox
   ```

2. 設定 CMake 並建置：

   ```powershell
   "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" -S . -B build
   "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --build build --config Release --target QtToolbox
   ```

3. 執行程式：

   ```powershell
   D:\Neil\Projects\C++\ToolBox\build\Release\QtToolbox.exe
   ```

## 無邊框視窗設計

這個專案使用 `Qt::FramelessWindowHint` 來移除作業系統原生視窗邊框，並搭配透明背景與 Windows DWM 毛玻璃效果：

- `setWindowFlags(Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);`
- `setAttribute(Qt::WA_TranslucentBackground);`

在 Windows 上，程式會透過 `DwmSetWindowAttribute` 啟用深色模式與模糊效果，以保留毛玻璃外觀。

## 拖曳邏輯

無邊框視窗不能直接依賴系統邊框拖移，因此需要手動判斷拖曳區域。這個專案採用標題列（titleBar）作為拖曳區：

- 只有標題列可拖曳視窗
- 按鈕與內容區不會被誤判為拖曳
- 這樣能保留 Fluent 並避免互動衝突

## 樣式系統

主題樣式位於：

- `src/styles.qss`

這份 QSS 定義了：

- 深色磨砂背景
- 透明/半透明面板
- 圓角按鈕
- 藍色 accent
- 明暗互動效果

## 主要檔案

- `src/main.cpp`：程式入口
- `src/mainwindow.cpp`：主視窗與拖曳邏輯
- `src/loadingwindow.cpp`：啟動載入畫面
- `src/styles.qss`：全域 Fluent UI 樣式
- `src/model.*`：資料模型

## 常見問題

### 1. 視窗無法拖動

請確認拖曳只在標題列區域按住滑鼠，並避免在內容區或按鈕上拖曳。

### 2. 毛玻璃效果沒有出現

確認系統為 Windows 10/11，且程式已經以桌面應用方式執行。

### 3. 不能直接雙擊執行

請使用 Visual Studio 的 CMake 產生的 Release 執行檔，避免直接使用未建置版本。

## 授權

本專案為學習與個人開發用途，請視實際需求自行確認授權條件。
