# 學生資料存取

[![C build and tests](https://github.com/coolooo1/student-data-access/actions/workflows/ci.yml/badge.svg)](https://github.com/coolooo1/student-data-access/actions/workflows/ci.yml)

使用 **C11 與單向鏈結串列** 製作的終端機程式，可新增學生、刪除學生、修改成績及列印資料。適合練習結構體、指標、動態記憶體、鏈結串列與輸入驗證。

> 資料只儲存在執行期間的記憶體中；結束程式後會清空。這是資料結構練習專案，目前沒有檔案、資料庫或跨次執行的保存功能。

## 功能

| 選單 | 操作 | 行為 |
| --- | --- | --- |
| 1 | 新增學生 | 檢查代號是否重複，依新增順序加入串列 |
| 2 | 刪除學生 | 依代號移除節點並釋放記憶體 |
| 3 | 修改學生 | 依代號更新成績，不修改姓名與代號 |
| 4 | 列印學生 | 顯示所有學生的代號、姓名與成績 |
| 5 | 結束程式 | 釋放所有節點後退出 |

其他處理：非數字與越界輸入會提示重試；姓名可含空白及 UTF-8 中文；輸入過長會清除該行並重試；遇到 EOF 會正常結束。

## 快速開始

需要支援 C11 的 GCC 或 Clang。執行程式不需要 Python，也不依賴第三方 C 函式庫；跑自動測試才需要 Python 3。

下載專案：

```sh
git clone https://github.com/coolooo1/student-data-access.git student-records
cd student-records
```

也可以在 GitHub 點選 **Code → Download ZIP** 後解壓縮，於專案根目錄開啟終端機。

### Windows PowerShell（GCC）

先安裝 GCC，例如 MSYS2 的 UCRT64 工具鏈，並讓 `gcc` 可從 PATH 執行。確認 `gcc --version` 可運作，再編譯：

```powershell
New-Item -ItemType Directory -Force build | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/student_manager.c -o build/student_manager.exe
if ($LASTEXITCODE -eq 0) { .\build\student_manager.exe }
```

請使用支援 UTF-8 的終端機。若中文顯示錯誤，可先執行 `chcp 65001`。原始碼及範例檔均使用 UTF-8。

### Linux / macOS

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra -Wpedantic -O2 src/student_manager.c -o build/student_manager
./build/student_manager
```

若已安裝 GNU Make，也可以執行 `make`、`make test` 與 `make clean`。Makefile 使用 POSIX shell 指令，Windows 請在 MSYS2/Git Bash 內使用；PowerShell 請使用上面的直接編譯方式。macOS 可使用 `make CC=clang`。

## 操作範例

啟動後會看到：

```text
=================================
1: 輸入學生資料
2: 刪除學生資料
3: 修改學生資料
4: 列印學生資料
5: 結束程式
輸入選單編號:
```

依序輸入 `1`、`101`、`王 小明`、`80`，新增一筆學生資料；輸入 `3`、`101`、`95` 修改成績；輸入 `4` 列印：

```text
代號:101
名稱:王 小明
分數:95
```

輸入 `2`、`101` 可刪除這名學生；輸入 `5` 結束程式。資料不存在時會顯示提示。新增時若代號重複，會立即回到主選單，不再詢問姓名與成績。

完整示範輸入放在 [examples/demo_input.txt](examples/demo_input.txt)。Linux/macOS 可執行：

```sh
./build/student_manager < examples/demo_input.txt
```

Windows PowerShell 可用 Python 保留檔案的 UTF-8 原始位元組：

```powershell
python -c "import pathlib,subprocess; subprocess.run(['build/student_manager.exe'], input=pathlib.Path('examples/demo_input.txt').read_bytes(), check=True)"
```

## 輸入規則與限制

| 欄位 | 規則 |
| --- | --- |
| 代號 | 正整數，範圍 `1` 到平台的 `INT_MAX`（一般為 `2147483647`），不可重複 |
| 姓名 | 去除前後空白後不可為空；保留中間空白，最多 95 個 UTF-8 位元組 |
| 成績 | 整數 `0` 到 `100`，允許邊界值 |

位元組數與字數不同：常見中文字在 UTF-8 中占 3 個位元組，95 個位元組通常可容納 31 個這類中文字。程式限制位元組長度，不驗證完整 Unicode 編碼或控制字元。互動輸入請使用一般文字，不支援二進位輸入。

本專案沒有登入、排序、搜尋選單、姓名修改、永久儲存或圖形介面，亦不適合直接用作正式校務系統。

## 專案結構

```text
.
├── src/student_manager.c          # 維護中的 C11 主程式
├── tests/test_cli.py              # 12 項 CLI 行為測試
├── examples/demo_input.txt        # 中文及英文操作範例
├── docs/DESIGN.md                 # 資料結構與程式設計
├── docs/USAGE.md                  # 操作步驟、疑難排解
├── .github/workflows/ci.yml       # 編譯、行為及記憶體檢查
├── .github/ISSUE_TEMPLATE/        # 問題與功能建議範本
├── .github/pull_request_template.md
├── Makefile
├── CONTRIBUTING.md
├── CHANGELOG.md
└── 儲存學生資料.c                 # 保留的原始版本，供學習與對照
```

請編譯 `src/student_manager.c`。根目錄的 `儲存學生資料.c` 是未改動的原始版本，保留了舊有的輸入與記憶體處理問題，未納入目前的編譯及測試。

## 測試

先完成編譯，再執行：

```sh
python3 tests/test_cli.py
```

Windows 使用 `python tests/test_cli.py`。測試涵蓋新增、修改、刪除串列不同位置、重複代號、缺少資料、非法整數、成績邊界、姓名長度、EOF、CRLF 及重新執行後資料清空。可用環境變數 `STUDENT_MANAGER_BIN` 指定其他執行檔。

[GitHub Actions](https://github.com/coolooo1/student-data-access/actions) 會在 push、pull request 或手動觸發時，以 GCC 的嚴格警告設定編譯，執行測試，再用 AddressSanitizer / UndefinedBehaviorSanitizer 執行同一組測試。設定依據：[GitHub 工作流程語法](https://docs.github.com/en/actions/reference/workflows-and-actions/workflow-syntax)與 [GCC 檢測選項](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html)。

## 延伸閱讀與參與

- [程式設計說明](docs/DESIGN.md)
- [完整使用指南與常見問題](docs/USAGE.md)
- [貢獻指南](CONTRIBUTING.md)
- [版本變更紀錄](CHANGELOG.md)
- [回報問題或提出建議](https://github.com/coolooo1/student-data-access/issues)

## 授權

此儲存庫目前未指定開源授權；公開可見不代表已授予任意重用、修改或再散布的權利。若要在其他專案使用，請先向作者確認。未擅自新增 MIT 等授權條款。
