/*
 * AW93105DNR register map and default values
 * Based on official AWINIC aw9310x_reg.h (driver v2.2.0)
 * Adapted for ESPHome: removed aw_type.h dependency, removed reg_access table.
 *
 * ВАЖНО: таблица дефолтов взята из АКТИВНОЙ (не закомментированной) версии
 * официального aw9310x_reg.h. Значения отличаются от закомментированного
 * блока в оригинале — см. комментарии ниже.
 */
#ifndef AW9310X_REG_H
#define AW9310X_REG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/********************************************
 * Register List
 ********************************************/
#define REG_SCANCTRL0           0x0000
#define REG_SCANCTRL1           0x0004
#define REG_SCANCTRL2           0x0008
#define REG_SCANCTRL3           0x000C
#define REG_AFECFG0_CH0         0x0010
#define REG_AFECFG1_CH0         0x0014
#define REG_AFECFG2_CH0         0x0018
#define REG_AFECFG3_CH0         0x001C
#define REG_AFECFG4_CH0         0x0020
#define REG_AFECFG0_CH1         0x0024
#define REG_AFECFG1_CH1         0x0028
#define REG_AFECFG2_CH1         0x002C
#define REG_AFECFG3_CH1         0x0030
#define REG_AFECFG4_CH1         0x0034
#define REG_AFECFG0_CH2         0x0038
#define REG_AFECFG1_CH2         0x003C
#define REG_AFECFG2_CH2         0x0040
#define REG_AFECFG3_CH2         0x0044
#define REG_AFECFG4_CH2         0x0048
#define REG_AFECFG0_CH3         0x004C
#define REG_AFECFG1_CH3         0x0050
#define REG_AFECFG2_CH3         0x0054
#define REG_AFECFG3_CH3         0x0058
#define REG_AFECFG4_CH3         0x005C
#define REG_AFECFG0_CH4         0x0060
#define REG_AFECFG1_CH4         0x0064
#define REG_AFECFG2_CH4         0x0068
#define REG_AFECFG3_CH4         0x006C
#define REG_AFECFG4_CH4         0x0070
#define REG_AFECFG0_CH5         0x0074
#define REG_AFECFG1_CH5         0x0078
#define REG_AFECFG2_CH5         0x007C
#define REG_AFECFG3_CH5         0x0080
#define REG_AFECFG4_CH5         0x0084
#define REG_FIRMVERSION         0x0088
#define REG_STAT0               0x0090
#define REG_STAT1               0x0094
#define REG_STAT2               0x0098
#define REG_PROXINTEN           0x009C
#define REG_FILTREF0_CH0        0x00A0
#define REG_FILTREF1_CH0        0x00A4
#define REG_BLFILT1_CH0         0x00A8
#define REG_BLFILT2_CH0         0x00AC
#define REG_PROXCTRL_CH0        0x00B0
#define REG_PROXTH0_CH0         0x00B8
#define REG_PROXTH1_CH0         0x00BC
#define REG_PROXTH2_CH0         0x00C0
#define REG_PROXTH3_CH0         0x00C4
#define REG_STDDET_CH0          0x00C8
#define REG_INITPROX0_CH0       0x00CC
#define REG_INITPROX1_CH0       0x00D0
#define REG_DATAOFFSET_CH0      0x00D4
#define REG_CORRTARDATA_CH0     0x00D8
#define REG_FILTREF0_CH1        0x00DC
#define REG_FILTREF1_CH1        0x00E0
#define REG_BLFILT1_CH1         0x00E4
#define REG_BLFILT2_CH1         0x00E8
#define REG_PROXCTRL_CH1        0x00EC
#define REG_PROXTH0_CH1         0x00F4
#define REG_PROXTH1_CH1         0x00F8
#define REG_PROXTH2_CH1         0x00FC
#define REG_PROXTH3_CH1         0x0100
#define REG_STDDET_CH1          0x0104
#define REG_INITPROX0_CH1       0x0108
#define REG_INITPROX1_CH1       0x010C
#define REG_DATAOFFSET_CH1      0x0110
#define REG_CORRTARDATA_CH1     0x0114
#define REG_FILTREF0_CH2        0x0118
#define REG_FILTREF1_CH2        0x011C
#define REG_BLFILT1_CH2         0x0120
#define REG_BLFILT2_CH2         0x0124
#define REG_PROXCTRL_CH2        0x0128
#define REG_PROXTH0_CH2         0x0130
#define REG_PROXTH1_CH2         0x0134
#define REG_PROXTH2_CH2         0x0138
#define REG_PROXTH3_CH2         0x013C
#define REG_STDDET_CH2          0x0140
#define REG_INITPROX0_CH2       0x0144
#define REG_INITPROX1_CH2       0x0148
#define REG_DATAOFFSET_CH2      0x014C
#define REG_BASELINE_CH2        0x0150
#define REG_FILTREF0_CH3        0x0154
#define REG_FILTREF1_CH3        0x0158
#define REG_BLFILT1_CH3         0x015C
#define REG_BLFILT2_CH3         0x0160
#define REG_PROXCTRL_CH3        0x0164
#define REG_PROXTH0_CH3         0x016C
#define REG_PROXTH1_CH3         0x0170
#define REG_PROXTH2_CH3         0x0174
#define REG_PROXTH3_CH3         0x0178
#define REG_STDDET_CH3          0x017C
#define REG_INITPROX0_CH3       0x0180
#define REG_INITPROX1_CH3       0x0184
#define REG_DATAOFFSET_CH3      0x0188
#define REG_CORRTARDATA_CH3     0x018C
#define REG_FILTREF0_CH4        0x0190
#define REG_FILTREF1_CH4        0x0194
#define REG_BLFILT1_CH4         0x0198
#define REG_BLFILT2_CH4         0x019C
#define REG_PROXCTRL_CH4        0x01A0
#define REG_PROXTH0_CH4         0x01A8
#define REG_PROXTH1_CH4         0x01AC
#define REG_PROXTH2_CH4         0x01B0
#define REG_PROXTH3_CH4         0x01B4
#define REG_STDDET_CH4          0x01B8
#define REG_INITPROX0_CH4       0x01BC
#define REG_INITPROX1_CH4       0x01C0
#define REG_DATAOFFSET_CH4      0x01C4
#define REG_CORRTARDATA_CH4     0x01C8
#define REG_FILTREF0_CH5        0x01CC
#define REG_FILTREF1_CH5        0x01D0
#define REG_BLFILT1_CH5         0x01D4
#define REG_BLFILT2_CH5         0x01D8
#define REG_PROXCTRL_CH5        0x01DC
#define REG_PROXTH0_CH5         0x01E4
#define REG_PROXTH1_CH5         0x01E8
#define REG_PROXTH2_CH5         0x01EC
#define REG_PROXTH3_CH5         0x01F0
#define REG_STDDET_CH5          0x01F4
#define REG_INITPROX0_CH5       0x01F8
#define REG_INITPROX1_CH5       0x01FC
#define REG_DATAOFFSET_CH5      0x0200
#define REG_CORRTARDATA_CH5     0x0204
#define REG_REFACFG             0x0208
#define REG_REFBCFG             0x020C
#define REG_VALID_CH0           0x0210
#define REG_VALID_CH1           0x0214
#define REG_VALID_CH2           0x0218
#define REG_VALID_CH3           0x021C
#define REG_VALID_CH4           0x0220
#define REG_VALID_CH5           0x0224
#define REG_BASELINE_CH0        0x0228
#define REG_DIFF_CH0            0x0240
#define REG_DIFF_CH1            0x0244
#define REG_DIFF_CH2            0x0248
#define REG_DIFF_CH3            0x024C
#define REG_DIFF_CH4            0x0250
#define REG_DIFF_CH5            0x0254
#define REG_AMID_CH0            0x0258
#define REG_DIFF_CH7            0x025C
#define REG_AMAD_CH0            0x0270
#define REG_AAMD_CH0            0x0288
#define REG_SMID_CH0            0x02A0
#define REG_SMAD_CH0            0x02B8
#define REG_APP_DATA_CH0        0x02D0
#define REG_APP_DATA_CH1        0x02D4
#define REG_APP_DATA_CH2        0x02D8
#define REG_APP_DATA_CH3        0x02DC
#define REG_APP_DATA_CH4        0x02E0
#define REG_APP_DATA_CH5        0x02E4
#define REG_LOPT_CH0            0x02E8
#define REG_APP_DATA_CH7        0x02EC
#define REG_VAPD_CH0            0x0300
#define REG_VADD_CH0            0x0318
#define REG_PSCBD_CH0           0x0330
#define REG_AFD_CH0             0x0348
#define REG_EEDA0               0x0408
#define REG_EEDA1               0x040C
#define REG_FWV                 0x0410
#define REG_DARE                0x41FC
#define REG_DICR                0x4400
#define REG_ITRE                0x4410
#define REG_PUUC                0x4420
#define REG_PUDN                0x4430
#define REG_IEB                 0x4440
#define REG_PSR0                0x4450
#define REG_PSR1                0x4460
#define REG_CONRG               0x4470
#define REG_CMD                 0xF008
#define REG_HOSTIRQSRC          0xF080
#define REG_HOSTIRQEN           0xF084
#define REG_MCR                 0xF800
#define REG_ACR                 0xF804
#define REG_HOSTCTRL1           0xFF00
#define REG_HOSTCTRL2           0xFF0C
#define REG_CHIP_ID             0xFF10
#define REG_ATN                 0xFFE0
#define REG_HAAPEREN            0xFFF4
#define REG_GPIODATA            0x43FC

#define AW9310X_CHIP_ID         0xA961

struct aw9310x_reg_default_val {
  uint16_t addr;
  uint32_t data;
};

// АКТИВНАЯ таблица дефолтных значений из официального aw9310x_reg.h AWINIC v2.2.0.
// ВНИМАНИЕ: это НЕ тот блок, что закомментирован в оригинале — значения отличаются
// (см. 0x0000, 0x0010, 0x00B0, 0x009C, 0xF084, 0x0208/0x020C и др.).
const struct aw9310x_reg_default_val aw9310x_reg_default[] = {
  { .addr = 0x0000, .data = 0x00000707 },
  { .addr = 0x0004, .data = 0x03800014 },
  { .addr = 0x0008, .data = 0x0017A13E },
  { .addr = 0x000C, .data = 0x05000000 },
  { .addr = 0x0010, .data = 0x04056001 },
  { .addr = 0x0014, .data = 0x00000009 },
  { .addr = 0x0018, .data = 0xD81C8A07 },
  { .addr = 0x001C, .data = 0xFF000000 },
  { .addr = 0x0020, .data = 0x00000000 },
  { .addr = 0x0024, .data = 0x04056004 },
  { .addr = 0x0028, .data = 0x00000009 },
  { .addr = 0x002C, .data = 0xD81C8A07 },
  { .addr = 0x0030, .data = 0xFF000000 },
  { .addr = 0x0034, .data = 0x00000000 },
  { .addr = 0x0038, .data = 0x04056010 },
  { .addr = 0x003C, .data = 0x00000009 },
  { .addr = 0x0040, .data = 0xD81C8A07 },
  { .addr = 0x0044, .data = 0xFF000000 },
  { .addr = 0x0048, .data = 0x00000000 },
  { .addr = 0x004C, .data = 0x00050000 },
  { .addr = 0x0050, .data = 0x00000009 },
  { .addr = 0x0054, .data = 0xD81C8A07 },
  { .addr = 0x0058, .data = 0xFF000000 },
  { .addr = 0x005C, .data = 0x00000000 },
  { .addr = 0x0060, .data = 0x00050000 },
  { .addr = 0x0064, .data = 0x00000009 },
  { .addr = 0x0068, .data = 0xD81C0207 },
  { .addr = 0x006C, .data = 0xFF000000 },
  { .addr = 0x0070, .data = 0x00000000 },
  { .addr = 0x0074, .data = 0x00050000 },
  { .addr = 0x0078, .data = 0x00000009 },
  { .addr = 0x007C, .data = 0xD81C0207 },
  { .addr = 0x0080, .data = 0xFF000000 },
  { .addr = 0x0084, .data = 0x00000000 },
  { .addr = 0x00A0, .data = 0xE0000000 },
  { .addr = 0x00A4, .data = 0x00000000 },
  { .addr = 0x00A8, .data = 0x000008D2 },
  { .addr = 0x00AC, .data = 0x00000000 },
  { .addr = 0x00B0, .data = 0x00001000 },
  { .addr = 0x00B4, .data = 0x0000000F },
  { .addr = 0x00BC, .data = 0x00000000 },
  { .addr = 0x00C0, .data = 0x00000000 },
  { .addr = 0x00C4, .data = 0x00000000 },
  { .addr = 0x00C8, .data = 0x00000000 },
  { .addr = 0x00CC, .data = 0x00000000 },
  { .addr = 0x00D0, .data = 0x00000000 },
  { .addr = 0x00D4, .data = 0x00000000 },
  { .addr = 0x00D8, .data = 0x00000000 },
  { .addr = 0x00DC, .data = 0xE0000000 },
  { .addr = 0x00E0, .data = 0x00000000 },
  { .addr = 0x00E4, .data = 0x000008D2 },
  { .addr = 0x00E8, .data = 0x00000000 },
  { .addr = 0x00EC, .data = 0x00001000 },
  { .addr = 0x00F0, .data = 0x0000000F },
  { .addr = 0x00F8, .data = 0x00000000 },
  { .addr = 0x00FC, .data = 0x00000000 },
  { .addr = 0x0100, .data = 0x00000000 },
  { .addr = 0x0104, .data = 0x00000000 },
  { .addr = 0x0108, .data = 0x00000000 },
  { .addr = 0x010C, .data = 0x00000000 },
  { .addr = 0x0110, .data = 0x00000000 },
  { .addr = 0x0114, .data = 0x00000000 },
  { .addr = 0x0118, .data = 0xE0000000 },
  { .addr = 0x011C, .data = 0x00000000 },
  { .addr = 0x0120, .data = 0x000008D2 },
  { .addr = 0x0124, .data = 0x00000000 },
  { .addr = 0x0128, .data = 0x00001000 },
  { .addr = 0x012C, .data = 0x0000000F },
  { .addr = 0x0134, .data = 0x00000000 },
  { .addr = 0x0138, .data = 0x00000000 },
  { .addr = 0x013C, .data = 0x00000000 },
  { .addr = 0x0140, .data = 0x00000000 },
  { .addr = 0x0144, .data = 0x00000000 },
  { .addr = 0x0148, .data = 0x00000000 },
  { .addr = 0x014C, .data = 0x00000000 },
  { .addr = 0x0150, .data = 0x00000000 },
  { .addr = 0x0154, .data = 0xE0400000 },
  { .addr = 0x0158, .data = 0x00000000 },
  { .addr = 0x015C, .data = 0x000008D2 },
  { .addr = 0x0160, .data = 0x00000000 },
  { .addr = 0x0164, .data = 0x00000000 },
  { .addr = 0x0168, .data = 0x0000000F },
  { .addr = 0x0170, .data = 0x00000000 },
  { .addr = 0x0174, .data = 0x00000000 },
  { .addr = 0x0178, .data = 0x00000000 },
  { .addr = 0x017C, .data = 0x00000000 },
  { .addr = 0x0180, .data = 0x00000000 },
  { .addr = 0x0184, .data = 0x00000000 },
  { .addr = 0x0188, .data = 0x00000000 },
  { .addr = 0x018C, .data = 0x00000000 },
  { .addr = 0x0190, .data = 0xE0400000 },
  { .addr = 0x0194, .data = 0x00000000 },
  { .addr = 0x0198, .data = 0x000008D2 },
  { .addr = 0x019C, .data = 0x00000000 },
  { .addr = 0x01A0, .data = 0x00000000 },
  { .addr = 0x01A4, .data = 0x0000000F },
  { .addr = 0x01AC, .data = 0x00000000 },
  { .addr = 0x01B0, .data = 0x00000000 },
  { .addr = 0x01B4, .data = 0x00000000 },
  { .addr = 0x01B8, .data = 0x00000000 },
  { .addr = 0x01BC, .data = 0x00000000 },
  { .addr = 0x01C0, .data = 0x00000000 },
  { .addr = 0x01C4, .data = 0x00000000 },
  { .addr = 0x01C8, .data = 0x00000000 },
  { .addr = 0x01CC, .data = 0xE0400000 },
  { .addr = 0x01D0, .data = 0x00000000 },
  { .addr = 0x01D4, .data = 0x000008D2 },
  { .addr = 0x01D8, .data = 0x00000000 },
  { .addr = 0x01DC, .data = 0x00000000 },
  { .addr = 0x01E0, .data = 0x0000000F },
  { .addr = 0x01E4, .data = 0x00000000 },
  { .addr = 0x01E8, .data = 0x00000000 },
  { .addr = 0x01EC, .data = 0x00000000 },
  { .addr = 0x01F0, .data = 0x00000000 },
  { .addr = 0x01F4, .data = 0x00000000 },
  { .addr = 0x01F8, .data = 0x00000000 },
  { .addr = 0x01FC, .data = 0x00000000 },
  { .addr = 0x0200, .data = 0x00000000 },
  { .addr = 0x0204, .data = 0x00000000 },
  { .addr = 0x0208, .data = 0x0000000D },
  { .addr = 0x020C, .data = 0x0000000D },
  { .addr = 0x41FC, .data = 0x00000000 },
  { .addr = 0x4400, .data = 0x00000000 },
  { .addr = 0x4410, .data = 0x00000000 },
  { .addr = 0x4420, .data = 0x00000000 },
  { .addr = 0x4430, .data = 0x00000000 },
  { .addr = 0x4440, .data = 0x00000000 },
  { .addr = 0x4450, .data = 0x00000000 },
  { .addr = 0x4460, .data = 0x00000000 },
  { .addr = 0x4470, .data = 0x00000000 },
  { .addr = 0xF084, .data = 0x00000606 },
  { .addr = 0xF800, .data = 0x00000000 },
  { .addr = 0xF804, .data = 0x00004C00 },
  { .addr = 0xF8C0, .data = 0x00000000 },
  { .addr = 0xF8D0, .data = 0x00000000 },
  { .addr = 0xF8D4, .data = 0x00000000 },
  { .addr = 0xFF00, .data = 0x00000301 },
  { .addr = 0xFF0C, .data = 0x01000000 },
  { .addr = 0xFFE0, .data = 0x00000000 },
  { .addr = 0xFFF0, .data = 0x00000000 },
  { .addr = 0xFFF4, .data = 0x00004011 },
  { .addr = 0xFFF8, .data = 0x00000000 },
  { .addr = 0xFFFC, .data = 0x00000000 },
  { .addr = 0x009C, .data = 0x30373730 },
  // Пороги по умолчанию (в оригинале идут отдельным блоком в конце).
  // CH0..CH2 = 120000, CH3/CH4 = 0 (каналы 3/4 по умолчанию выключены).
  { .addr = 0x00B8, .data = 0x0001D4C0 },  // PROXTH0_CH0
  { .addr = 0x00F4, .data = 0x0001D4C0 },  // PROXTH0_CH1
  { .addr = 0x0130, .data = 0x0001D4C0 },  // PROXTH0_CH2
  { .addr = 0x016C, .data = 0x00000000 },  // PROXTH0_CH3
  { .addr = 0x01A8, .data = 0x00000000 },  // PROXTH0_CH4
};

#ifdef __cplusplus
}
#endif
#endif  // AW9310X_REG_H