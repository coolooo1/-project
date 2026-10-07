# 貢獻指南

歡迎透過 Issue 提出問題或功能建議，或以 Pull Request 提交修改。

## 本機開發

1. 下載專案並依 README 完成編譯。
2. 建立分支，例如 `git switch -c fix/input-validation`。
3. 修改 `src/student_manager.c`；根目錄的原始版本保留供歷史對照。
4. 使用 `-std=c11 -Wall -Wextra -Wpedantic -Werror` 編譯，處理所有警告。
5. 執行 `python3 tests/test_cli.py`（Windows 使用 `python`）。
6. 若修改可觀察到的行為，加入對應測試並同步更新 README、操作指南或變更紀錄。
7. 提交變更並建立 Pull Request，說明問題、解法及驗證方式。

## 風格與範圍

- 使用 4 個空白縮排，維持 C11 與標準 C 函式庫相容。
- 所有輸入均須檢查；配置成功的記憶體必須有釋放路徑。
- 中文文件及輸入範例使用 UTF-8；不要提交 `build/` 或編譯產物。
- 新增依賴或持久化格式前，先說明用途與相容性影響。
- 測試應驗證使用者操作的結果及重要邊界，避免只檢查實作細節。

GitHub Actions 會進行嚴格編譯、CLI 測試及 sanitizer 測試。報告問題時請提供作業系統、編譯器版本、完整操作輸入、預期與實際結果；避免上傳真實學生個人資料。

儲存庫目前未指定授權，提交或重用內容前請先與作者確認授權安排。
