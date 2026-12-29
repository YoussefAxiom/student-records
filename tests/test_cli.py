import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(tempfile.mkdtemp()) / "program"


def build():
    """Compile main.cpp once with the warnings the project claims to keep clean."""
    return subprocess.run(
        ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2", "-o", str(BINARY), str(ROOT / "main.cpp")],
        capture_output=True, text=True,
    )


def run(stdin_text: str):
    return subprocess.run([str(BINARY)], input=stdin_text, capture_output=True, text=True, cwd=ROOT, timeout=30)


class ProgramTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        result = build()
        if result.returncode != 0:
            raise AssertionError(f"build failed:\n{result.stderr}")

    def test_it_builds_without_warnings(self):
        self.assertTrue(BINARY.exists())

    def test_exit_option_leaves_the_program(self):
        result = run("0\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("0) Exit", result.stdout)

    def test_the_menu_is_shown(self):
        result = run("0\n")
        self.assertIn("Choice:", result.stdout)


if __name__ == "__main__":
    unittest.main()
