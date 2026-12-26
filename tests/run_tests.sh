#!/bin/sh
# 用系统自带的 readelf 做交叉验证：我们输出的入口地址必须和 readelf 一致。
set -u

BIN=./minielf
fail=0

pass() { printf '  ok    %s\n' "$1"; }
bad()  { printf '  FAIL  %s\n' "$1"; fail=$((fail + 1)); }

if [ ! -x "$BIN" ]; then
    echo "找不到 $BIN，先运行 make"
    exit 1
fi

TARGET=/bin/ls

if [ -x "$TARGET" ]; then
    expected=$("readelf" -h "$TARGET" | awk -F: '/Entry point address/ {gsub(/ /, "", $2); print $2}')
    actual=$("$BIN" "$TARGET" | awk '/^entry:/ {print $2}')
    if [ "$actual" = "$expected" ]; then
        pass "入口地址与 readelf 一致 ($actual)"
    else
        bad "入口地址不一致：期望 $expected，实际 $actual"
    fi

    if "$BIN" "$TARGET" | grep -q 'ELF64 little-endian'; then
        pass "文件头输出格式正确"
    else
        bad "文件头输出格式不符"
    fi
else
    echo "  跳过  $TARGET 不存在"
fi

if "$BIN" README.md >/dev/null 2>&1; then
    bad "非 ELF 文件应当返回非零退出码"
else
    pass "非 ELF 文件被正确拒绝"
fi

if "$BIN" /nonexistent >/dev/null 2>&1; then
    bad "不存在的文件应当返回非零退出码"
else
    pass "不存在的文件被正确拒绝"
fi

echo
if [ "$fail" -eq 0 ]; then
    echo "全部通过"
    exit 0
fi
echo "$fail 项失败"
exit 1
