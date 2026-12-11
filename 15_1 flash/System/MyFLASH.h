#ifndef _MYFLASH_H
#define _MYFLASH_H

uint32_t MyFLASH_ReadWord(uint32_t Address);
uint16_t MyFLASH_ReadHalfWord(uint32_t Address);
uint8_t MyFLASH_ReadByte(uint32_t Address);
void MyFLASH_EraseAllPages(void);

void MyFLASH_ErasePage(uint32_t PageAddress);

void MyFLASH_programWord(uint32_t Address,uint32_t Data);

void MyFLASH_programHalfWord(uint32_t Address,uint16_t Data);







#endif


