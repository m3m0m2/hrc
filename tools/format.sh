#!/bin/bash
# SPDX-FileCopyrightText: © 2026 Mauro Meneghin
# SPDX-License-Identifier: MIT

set -e
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

for f in $(find "$SCRIPT_DIR/../src" -name '*.cpp' -or -name '*.hpp')
do
    clang-format -i "$f"
done
