#ifndef MINIELF_ELF_H
#define MINIELF_ELF_H

#include <stddef.h>
#include <stdint.h>

#define EI_NIDENT 16
#define ELF64_EHDR_SIZE 64

/*
 * ELF 文件头（64 位）。
 * 直接从原始字节 memcpy 过来，避免结构体对齐带来的偏移错位。
 */
typedef struct {
    unsigned char e_ident[EI_NIDENT];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
} Elf64_Ehdr;

/* 把整个文件读进内存，返回 malloc 分配出的缓冲区；失败返回 NULL。 */
unsigned char *elf_read_file(const char *path, size_t *size_out);

/* 校验魔数并解析文件头。成功返回 0，不是 64 位 ELF 返回 -1。 */
int elf_parse_header(const unsigned char *buf, size_t size, Elf64_Ehdr *hdr);

const char *elf_type_name(uint16_t e_type);
const char *elf_machine_name(uint16_t e_machine);

#endif /* MINIELF_ELF_H */
