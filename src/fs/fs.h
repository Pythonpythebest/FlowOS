#pragma once

#include "../../include/bool.h"
#include "../../include/int.h"
#include "../../include/def.h"

#define BLOCKSIZE 512
#define ATA_DATA       0x1F0
#define ATA_ERROR      0x1F1
#define ATA_SECCOUNT0  0x1F2
#define ATA_LBA0       0x1F3
#define ATA_LBA1       0x1F4
#define ATA_LBA2       0x1F5
#define ATA_HDDEVSEL   0x1F6
#define ATA_COMMAND    0x1F7
#define ATA_STATUS     0x1F7

#define ATA_CMD_WRITE_PIO 0x30

#define ATA_SR_BSY  0x80
#define ATA_SR_DRQ  0x08
#define ATA_SR_ERR  0x01
#define INODE_NAME_MAX 32

typedef enum
{
    INODE_FILE = 1,
    INODE_DIR = 2
} inode_type_t;

typedef struct Inode
{
    uint32_t inode_number;
    char name[INODE_NAME_MAX];

    inode_type_t type;
    K_bool is_dir;

    uint64_t size;

    uint32_t parent_inode; // inode number, NOT pointer
} Inode_t;

#define INODES_PER_BLOCK (BLOCKSIZE / sizeof(Inode_t))

void ata_wait_busy();
void ata_wait_drq();

void fs_write_sector(uint32_t sector, const void *buffer);
void fs_read_sector(uint32_t lba, void* buffer);
