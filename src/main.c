#include "elf.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static void usage(const char *prog)
{
    fprintf(stderr, "用法: %s <elf 文件>\n", prog);
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        usage(argv[0]);
        return 2;
    }

    size_t size = 0;
    unsigned char *buf = elf_read_file(argv[1], &size);
    if (buf == NULL) {
        fprintf(stderr, "无法读取文件: %s\n", argv[1]);
        return 2;
    }

    Elf64_Ehdr hdr;
    if (elf_parse_header(buf, size, &hdr) != 0) {
        fprintf(stderr, "不是有效的 64 位 ELF 文件: %s\n", argv[1]);
        free(buf);
        return 1;
    }

    printf("ELF64 %s-endian, type=%s, machine=%s\n",
           hdr.e_ident[5] == 1 ? "little" : "big",
           elf_type_name(hdr.e_type),
           elf_machine_name(hdr.e_machine));
    printf("entry: 0x%" PRIx64 "\n", hdr.e_entry);
    printf("program headers: %u at offset 0x%" PRIx64 "\n",
           (unsigned)hdr.e_phnum, hdr.e_phoff);
    printf("section headers: %u at offset 0x%" PRIx64 "\n",
           (unsigned)hdr.e_shnum, hdr.e_shoff);

    free(buf);
    return 0;
}
