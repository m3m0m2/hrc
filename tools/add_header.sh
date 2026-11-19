#!/bin/bash
# SPDX-FileCopyrightText: © 2026 Mauro Meneghin
# SPDX-License-Identifier: MIT

set -e
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

header=$(cat "$SCRIPT_DIR/header.txt")
lines=$(echo -e "$header" | wc -l)

for f in $(find "$SCRIPT_DIR/../src" -name '*.cpp' -or -name '*.hpp')
do
    exiting_header=$(head -${lines} "$f")
    # TODO: deal with header changes
    if [ "$header" = "$exiting_header" ]
    then
        echo "Skipping $f already including header"
        continue
    fi

    echo "Inserting header into $f"
    tmp="$f.tmp"
    mv "$f" "$tmp"
    cat "$SCRIPT_DIR/header.txt" "$tmp" > "$f"
    rm "$tmp"
done
