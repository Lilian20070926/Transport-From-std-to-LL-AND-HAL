#ifndef _W25Q24_H
#define _W25Q24_H
void W25Q24_Init(void);

void W25Q24_ReadID(uint8_t *MID, uint16_t *DID);

void W25Q24_PageProgram(uint32_t Address,uint8_t *DataArray,uint16_t Count);

void W25Q24_SectorErase(uint32_t Address);

void W25Q24_ReadData(uint32_t Address,uint8_t *DataArray,uint32_t Count);




#endif


