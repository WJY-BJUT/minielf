# minielf

用 C 从零手写一个 ELF 文件解析器：不依赖 libelf，逐字节读文件头、段表、节表，输出可以直接和系统 `readelf` 对照。

## 为什么写这个

做二进制安全绕不开 ELF。`readelf` 是个黑盒，自己写一遍才知道：

- 文件头里哪些字段在决定"这个程序能不能被加载"
- 段表（program header）是给加载器看的，节表（section header）是给链接器和调试器看的，两者不是一回事
- 后面做加固检测（NX / PIE / RELRO）时，判断依据到底在哪个字段上

## 快速开始

需要 Linux 环境（Windows 用 WSL2），Windows 原生没有 ELF 文件可解析。

```bash
sudo apt update && sudo apt install -y build-essential binutils
make
./minielf /bin/ls
```

输出：

```text
ELF64 little-endian, type=DYN (共享目标 / PIE), machine=x86-64
entry: 0x107fe0
program headers: 15 at offset 0x40
section headers: 34 at offset 0xad30a0
```

## 验证正确性

```bash
readelf -h /bin/ls   # 人工对照
make test            # 用 readelf 的结果做交叉验证
```

测试脚本会对比入口地址、检查输出格式、验证非 ELF 文件被拒绝。

## 路线图

- [x] ELF 文件头解析
- [x] 输出类型、架构、入口地址、段表/节表偏移
- [x] 基础测试 + GitHub Actions CI
- [ ] 段表（program headers）逐个解析并输出
- [ ] 节表（section headers）逐个解析并输出
- [ ] 解析 `.shstrtab`，把节索引还原成节名
- [ ] 符号表与动态导入函数
- [ ] 加固检测：NX / PIE / Full RELRO / Stack Canary
- [ ] 支持 32 位 ELF

## 目录结构

```text
minielf/
├── src/
│   ├── main.c        # 命令行入口
│   ├── elf.c         # 读文件、解析文件头
│   └── elf.h         # ELF 结构体与接口声明
├── tests/
│   └── run_tests.sh  # 用 readelf 交叉验证
├── .github/workflows/build.yml
└── Makefile
```

## 参考资料

- 《程序员的自我修养——链接、装载与库》
- `man 5 elf`
- [ELF 格式规范（System V ABI）](https://refspecs.linuxfoundation.org/elf/elf.pdf)
