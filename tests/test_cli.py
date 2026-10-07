"""Behavior tests for the compiled C executable; Python standard library only."""
import os
from pathlib import Path
import subprocess
import unittest

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(os.environ.get("STUDENT_MANAGER_BIN", ROOT / "build" / (
    "student_manager.exe" if os.name == "nt" else "student_manager"))).resolve()


class StudentManagerTests(unittest.TestCase):
    def run_program(self, data):
        result = subprocess.run([str(BINARY)], input=data, encoding="utf-8",
                                capture_output=True, timeout=5)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stderr, "")
        self.assertIn("程式結束", result.stdout)
        return result.stdout

    def test_empty_list(self):
        self.assertIn("沒有資料", self.run_program("4\n2\n1\n5\n"))

    def test_add_edit_print_and_delete(self):
        out = self.run_program("1\n101\n王 小明\n80\n3\n101\n95\n4\n2\n101\n4\n5\n")
        self.assertIn("代號:101\n名稱:王 小明\n分數:95", out)
        self.assertIn("資料已刪除", out)
        self.assertIn("沒有資料", out)

    def test_duplicate_id_returns_directly_to_menu(self):
        out = self.run_program("1\n1\nAlice\n70\n1\n1\n4\n5\n")
        self.assertIn("代號 1 的資料已存在", out)
        self.assertEqual(out.count("資料新增成功"), 1)
        self.assertIn("名稱:Alice\n分數:70", out)

    def test_missing_records(self):
        out = self.run_program("1\n1\nAlice\n70\n3\n999\n2\n999\n4\n5\n")
        self.assertIn("代號 999 資料不存在，回到主選單", out)
        self.assertIn("資料不存在", out)
        self.assertIn("名稱:Alice\n分數:70", out)

    def test_invalid_numbers_retry_without_losing_next_line(self):
        out = self.run_program("abc\n9\n1\n0\n2147483648\n2x\n2\nBob\n101\n-1\n80xyz\n80\n4\n5\n")
        self.assertIn("請輸入 1 到 5 之間的整數", out)
        self.assertIn("請輸入 1 到 2147483647 之間的整數", out)
        self.assertIn("請輸入 0 到 100 之間的整數", out)
        self.assertIn("代號:2\n名稱:Bob\n分數:80", out)

    def test_blank_long_and_whitespace_names(self):
        out = self.run_program("1\n1\n\n   \n" + "x" * 96 + "\n" + "y" * 500 +
                               "\n  Alice Smith  \n80\n4\n5\n")
        self.assertEqual(out.count("名稱不可空白"), 4)
        self.assertIn("名稱:Alice Smith\n分數:80", out)

    def test_name_byte_boundaries_and_score_boundaries(self):
        name = "王" * 31 + "ab"  # 95 UTF-8 bytes.
        out = self.run_program("1\n2147483647\n" + "王" * 32 + "\n" + name +
                               "\n0\n3\n2147483647\n100\n4\n5\n")
        self.assertEqual(out.count("名稱不可空白"), 1)
        self.assertIn("名稱:" + name + "\n分數:100", out)

    def test_delete_head_middle_tail_and_only_node(self):
        additions = "".join(f"1\n{i}\nStudent {i}\n80\n" for i in range(1, 5))
        out = self.run_program(additions + "2\n2\n2\n1\n2\n4\n4\n2\n3\n4\n5\n")
        self.assertEqual(out.count("資料已刪除"), 4)
        self.assertIn("代號:3\n名稱:Student 3", out)
        self.assertNotIn("代號:1\n名稱:", out)
        self.assertNotIn("代號:2\n名稱:", out)
        self.assertNotIn("代號:4\n名稱:", out)

    def test_eof_during_operations(self):
        for data in ("", "1\n", "1\n1\n", "1\n1\nAlice\n", "2\n", "3\n",
                     "1\n1\nAlice\n80\n3\n1\n", "1\n1\nAlice\n80\n"):
            with self.subTest(data=data):
                self.run_program(data)

    def test_crlf_and_final_line_without_newline(self):
        out = self.run_program("1\r\n1\r\nAlice\r\n80\r\n4\r\n5")
        self.assertIn("名稱:Alice\n分數:80", out)

    def test_overlong_number_and_no_newline_at_eof(self):
        out = self.run_program("9" * 1000 + "\n4\n5\n")
        self.assertIn("請輸入 1 到 5 之間的整數", out)
        self.assertIn("沒有資料", out)
        self.run_program("1\n1\n" + "x" * 1000)

    def test_records_do_not_persist_between_runs(self):
        self.run_program("1\n1\nAlice\n80\n5\n")
        out = self.run_program("4\n5\n")
        self.assertIn("沒有資料", out)
        self.assertNotIn("名稱:Alice", out)


if __name__ == "__main__":
    if not BINARY.is_file():
        raise SystemExit(f"Executable not found: {BINARY}. Compile the project first.")
    unittest.main()
