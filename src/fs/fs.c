#include "fs.h"
#include "../boot.h"
#include "../vga.h"
#include "../port_IO.h"
#include "../kernel/kernel.h"



static void ata_wait_busy() {
    while (inb(ATA_STATUS) & ATA_SR_BSY);
}

static void ata_wait_drq() {
    while (!(inb(ATA_STATUS) & ATA_SR_DRQ));
}


void fs_write_sector(uint32_t lba, const void* buffer) {
    ata_wait_busy();

    outb(ATA_HDDEVSEL, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_SECCOUNT0, 1);

    outb(ATA_LBA0, (uint8_t)(lba));
    outb(ATA_LBA1, (uint8_t)(lba >> 8));
    outb(ATA_LBA2, (uint8_t)(lba >> 16));

    outb(ATA_COMMAND, ATA_CMD_WRITE_PIO);

    ata_wait_busy();
    ata_wait_drq();

    const uint16_t* data = (const uint16_t*)buffer;

    for (int i = 0; i < 256; i++) {
        outw(ATA_DATA, data[i]);   // 256 words = 512 bytes
    }

    ata_wait_busy();

    if (inb(ATA_STATUS) & ATA_SR_ERR){
        // disk error — for now, just halt
        vga_set_color(VGA_BLACK, VGA_RED);
        vga_println("ERROR");
    }
}
void fs_read_sector(uint32_t lba, void* buffer) {
    ata_wait_busy();

    outb(ATA_HDDEVSEL, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_SECCOUNT0, 1);

    outb(ATA_LBA0, (uint8_t)(lba));
    outb(ATA_LBA1, (uint8_t)(lba >> 8));
    outb(ATA_LBA2, (uint8_t)(lba >> 16));

    outb(ATA_COMMAND, ATA_CMD_READ_PIO);

    ata_wait_busy();
    ata_wait_drq();

    uint16_t* data = (uint16_t*)buffer;

    for (int i = 0; i < 256; i++) {
        data[i] = inw(ATA_DATA);   // 256 words = 512 bytes
    }

    ata_wait_busy();

    if (inb(ATA_STATUS) & ATA_SR_ERR) {
        // disk error
        halt();
    }
}
