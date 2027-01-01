#!/usr/bin/env python

import subprocess
import sys
import unittest

from pathlib import Path
from tempfile import TemporaryDirectory
from textwrap import dedent, indent

from unittest_helpers import FIXTURE_DIR, load_fixture

# NOTE: This test file file only works with scripts/ added to PYTHONPATH so pylint can't find the imports
# pragma pylint: disable=import-error
from isolate_tests import extract_solidity_docs_cases, extract_yul_docs_cases
# pragma pylint: enable=import-error

CODE_BLOCK_RST_PATH = FIXTURE_DIR / 'code_block.rst'
CODE_BLOCK_RST_CONTENT = load_fixture(CODE_BLOCK_RST_PATH)
CODE_BLOCK_WITH_DIRECTIVES_RST_PATH = FIXTURE_DIR / 'code_block_with_directives.rst'
CODE_BLOCK_WITH_DIRECTIVES_RST_CONTENT = load_fixture(CODE_BLOCK_WITH_DIRECTIVES_RST_PATH)

def formatCase(text):
    """Formats code to contain only one indentation and terminate with a \n"""
    return indent(dedent(text.lstrip("\n")), "    ") + "\n"

class TestLanguageFilter(unittest.TestCase):
    def test_cpp_input(self):
        script = Path(__file__).resolve().parents[2] / 'scripts' / 'isolate_tests.py'
        for args, expected in [([], ['.sol']), (['-l', 'solidity'], ['.sol']), (['-l', 'yul'], [])]:
            with self.subTest(args=args), TemporaryDirectory() as tmp_dir:
                source = Path(tmp_dir) / 'example.cpp'
                source.write_text('auto code = R"(\ncontract C {}\n)";\n', encoding='utf8')
                subprocess.run([sys.executable, script, *args, source], cwd=tmp_dir, check=True)
                outputs = [path.suffix for path in Path(tmp_dir).iterdir() if path != source]
                self.assertEqual(outputs, expected)


class TestExtractDocsCases(unittest.TestCase):
    def setUp(self):
        self.maxDiff = 10000


    def test_solidity_block(self):
        expected_cases = [formatCase(case) for case in [
            """
                // SPDX-License-Identifier: GPL-3.0
                pragma solidity >=0.7.0 <0.9.0;

                contract C {
                    function foo() public view {}
                }

            """,
            """
                contract C {}
            """,
        ]]

        self.assertEqual(extract_solidity_docs_cases(CODE_BLOCK_RST_PATH), expected_cases)

    def test_solidity_block_with_directives(self):
        expected_cases = [formatCase(case) for case in [
            """
                // SPDX-License-Identifier: GPL-3.0
                pragma solidity >=0.7.0 <0.9.0;

                contract C {
                    function foo() public view {}
                }

            """,
            """
                contract C {}
            """,
            """
                contract D {}
                :linenos:
            """,
            """
                contract E {}
            """,
        ]]

        self.assertEqual(extract_solidity_docs_cases(CODE_BLOCK_WITH_DIRECTIVES_RST_PATH), expected_cases)

    def test_yul_block(self):
        expected_cases = [formatCase(case) for case in [
            """
            {
                let x := add(1, 5)
            }
            """,
            """
            // Yul code wrapped in object
            {
                {
                    let y := mul(3, 5)
                }
            }
            """,
            """
            // Yul code wrapped in named object
            object "Test" {
                {
                    let y := mul(6, 9)
                }
            }
            """,
        ]]

        self.assertEqual(extract_yul_docs_cases(CODE_BLOCK_RST_PATH), expected_cases)

    def test_yul_block_with_directives(self):
        expected_cases = [formatCase(case) for case in [
            """
            {
                let x := add(1, 5)
            }
            """,
            """
            // Yul code wrapped in object
            {
                let y := mul(3, 5)
            }
            """,
            """
            // Yul code wrapped in named object
            object "Test" {
                let y := mul(3, 5)
            :linenos:
            }
            """,
        ]]

        self.assertEqual(extract_yul_docs_cases(CODE_BLOCK_WITH_DIRECTIVES_RST_PATH), expected_cases)
