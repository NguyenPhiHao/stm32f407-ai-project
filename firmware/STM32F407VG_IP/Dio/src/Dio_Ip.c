#include "Dio_Ip.h"

#define GPIO_BASE_ADDR_LIST {0x40020000UL, 0x40020400UL, 0x40020800UL, 0x40020C00UL, 0x40021000UL, 0x40021400UL, 0x40021800UL, 0x40021C00UL, 0x40022000UL}

Dio_Ip_LevelType Dio_Ip_ReadChannel(uint8 PortIndex, uint8 PinIndex)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  uint32 idr = *(volatile uint32 *)(baseAddrs[PortIndex] + 0x10UL);
  return (Dio_Ip_LevelType)((idr >> PinIndex) & 0x01U);
}

void Dio_Ip_WriteChannel(uint8 PortIndex, uint8 PinIndex, Dio_Ip_LevelType Level)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  uint32 bsrrVal = 0U;
  if (Level != 0U)
  {
    bsrrVal = (1UL << PinIndex);
  }
  else
  {
    bsrrVal = (1UL << (PinIndex + 16U));
  }
  *(volatile uint32 *)(baseAddrs[PortIndex] + 0x18UL) = bsrrVal;
}

Dio_Ip_PortType Dio_Ip_ReadPort(uint8 PortIndex)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  return (Dio_Ip_PortType)(*(volatile uint32 *)(baseAddrs[PortIndex] + 0x10UL));
}

void Dio_Ip_WritePort(uint8 PortIndex, Dio_Ip_PortType Level)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  *(volatile uint32 *)(baseAddrs[PortIndex] + 0x14UL) = (uint32)Level;
}

Dio_Ip_LevelType Dio_Ip_FlipChannel(uint8 PortIndex, uint8 PinIndex)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  uint32 odr = *(volatile uint32 *)(baseAddrs[PortIndex] + 0x14UL);
  Dio_Ip_LevelType currentLevel = (Dio_Ip_LevelType)((odr >> PinIndex) & 0x01U);
  Dio_Ip_LevelType newLevel = (currentLevel != 0U) ? 0U : 1U;
  Dio_Ip_WriteChannel(PortIndex, PinIndex, newLevel);
  return newLevel;
}

void Dio_Ip_MaskedWritePort(uint8 PortIndex, Dio_Ip_PortType Level, Dio_Ip_PortType Mask)
{
  const uint32 baseAddrs[] = GPIO_BASE_ADDR_LIST;
  uint32 odr = *(volatile uint32 *)(baseAddrs[PortIndex] + 0x14UL);
  odr = (odr & ~((uint32)Mask)) | ((uint32)Level & (uint32)Mask);
  *(volatile uint32 *)(baseAddrs[PortIndex] + 0x14UL) = odr;
}

/* EOF Dio_Ip.c */
