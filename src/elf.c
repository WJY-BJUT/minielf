#include "elf.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char *elf_read_file(const char *path, size_t *size_out)
{
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        return NULL;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }
    long end = ftell(fp);
    if (end < 0) {
        fclose(fp);
        return NULL;
    }
    rewind(fp);

    size_t size = (size_t)end;
    unsigned char *buf = malloc(size == 0 ? 1 : size);
    if (buf == NULL) {
        fclose(fp);
        return NULL;
    }

    if (fread(buf, 1, size, fp) != size) {
        free(buf);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    *size_out = size;
    return buf;
}

int elf_parse_header(const unsigned char *buf, size_t size, Elf64_Ehdr *hdr)
{
    if (size < ELF64_EHDR_SIZE) {
        return -1;
    }
    if (buf[0] != 0x7f || buf[1] != 'E' || buf[2] != 'L' || buf[3] != 'F') {
        return -1;
    }
    /* EI_CLASS：1 表示 32 位，2 表示 64 位。当前只处理 64 位。 */
    if (buf[4] != 2) {
        return -1;
    }

    memcpy(hdr, buf, ELF64_EHDR_SIZE);
    return 0;
}

const char *elf_type_name(uint16_t e_type)
{
    switch (e_type) {
    case 1: return "REL (可重定位目标文件)";
    case 2: return "EXEC (可执行文件)";
    case 3: return "DYN (共享目标 / PIE)";
    case 4: return "CORE (核心转储)";
    default: return "UNKNOWN";
    }
}

const char *elf_machine_name(uint16_t e_machine)
{
    switch (e_machine) {
    case 3: return "x86";
    case 8: return "MIPS";
    case 20: return "PowerPC";
    case 40: return "ARM";
    case 62: return "x86-64";
    case 183: return "AArch64";
    case 243: return "RISC-V";
    default: return "UNKNOWN";
    }
}
