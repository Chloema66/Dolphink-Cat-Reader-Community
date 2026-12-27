#!/bin/bash
set -euo pipefail
sh test.sh
test "$(git -C upstream rev-parse HEAD)" = "448f4ef38d288565b3e3679262f3a92ae493dffe"
python3 prepare.py upstream cat.patch
python3 defer_stock_update.py
git -C upstream apply --check ../cat.patch
git -C upstream apply ../cat.patch
docker run --rm -v "$PWD/upstream:/project" -w /project espressif/idf:v5.5.5 bash -ec 'git config --global --add safe.directory /project; export IDF_TARGET=esp32s3; idf.py reconfigure; grep -qx "CONFIG_BOARD_TYPE_WAVESHARE_ESP32_S3_ePaper_3_97=y" sdkconfig; idf.py build'
mkdir -p dist
app=upstream/build/xiaozhi.bin
test -s "$app"
test "$(wc -c < "$app")" -le 4128768
cp "$app" dist/Cat-Reader-3.97-app.bin
cp LICENSE THIRD-PARTY-NOTICES.md README.md cards.tsv dist/
cd dist
shasum -a 256 *.bin | tee SHA256SUMS
