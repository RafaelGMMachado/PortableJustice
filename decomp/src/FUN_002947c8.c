#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void *FUN_0017c778(int);
void *GenericProjectileEffect_construct(void *, s32, s32);
void *WallGunProjectileEffect_construct(void *, s32, s32);
void *GorilliaShockRifleEffect_construct(void *, s32, s32, s32);
void *ParademonProjectileEffect_construct(void *, s32, s32);
void *DarkSeidSoldierProjectileEffect_construct(void *, s32, s32, s32);
void *FHeadMouthEffect_construct(void *, s32, s32);
void *GGroddScepterEffect_construct(void *, s32, s32);
void *WatchTowerMissile_construct(void *, s32, s32);
void *TBoySporeEffect_construct(void *, s32, s32);
void *AcidVomitEffect_construct(void *, s32, s32);
void *StickyLoogieEffect_construct(void *, s32, s32);
void *StickyLougieDebris_construct(void *, s32, s32);
void *RoboMissleEffect_construct(void *, s32, s32);
void *SonicAttackEffect_construct(void *, s32, s32);
void *ElectricArcEffect_construct(void *, s32, s32, s32);
void *BrainiacLightningBallEffect_construct(void *, s32, s32);
void *QueenBeeDronePistolEffect_construct(void *, s32, s32);
void *QueenBeeGoopShot_construct(void *, s32, s32);
void *RobotBlastProjectileEffect_construct(void *, s32, s32);
void *RobotBlastRedProjectileEffect_construct(void *, s32, s32);
void *RobotFlamethrowerParticleEffect_construct(void *, s32, s32);
void *SpaceCannonParticleEffect_construct(void *, s32, s32);
void *SpaceLaserTurretParticleEffect_construct(void *, s32, s32);
void *WhiteMartianPistolParticleEffect_construct(void *, s32, s32);
void *MachineGunEffect_construct(void *, s32, s32);
void *NormalArrowEffect_construct(void *, s32, s32);
void *PsychicPulseEffect_construct(void *, s32, s32);
void *MindControlEffect_construct(void *, s32, s32);
void *IceShardBlastEffect_construct(void *, s32, s32);
void *ExplodingArrowEffect_construct(void *, s32, s32);
void *RainingArrowEffect_construct(void *, s32, s32);
void *FireArrowEffect_construct(void *, s32, s32);
void *ShockArrowEffect_construct(void *, s32, s32);
void *BatarangEffect_construct(void *, s32, s32);
void *HomingBatarangEffect_construct(void *, s32, s32);
void *WaterboltEffect_construct(void *, s32, s32);
void *WhirlpoolEffect_construct(void *, s32, s32);
void *KeyRapidFireEffect_construct(void *, s32, s32);
void *PlasmaBoltEffect_construct(void *, s32, s32);
void *RapidFireEffect_construct(void *, s32, s32);
void *BullseyeEffect_construct(void *, s32, s32);
void *MaceThrowEffect_construct(void *, s32, s32);
void *GuardianLauncherEffect_construct(void *, s32, s32);
void *GuardianHomingEffect_construct(void *, s32, s32);

void *FUN_002947c8(void *arg0, s32 arg1, u32 arg2) {
    switch (arg2) {
    case 0x0:
        return RobotBlastProjectileEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x22:
        return RobotBlastRedProjectileEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x1:
        return RobotFlamethrowerParticleEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x2:
        return SpaceCannonParticleEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x3:
        return SpaceLaserTurretParticleEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x4:
        return WhiteMartianPistolParticleEffect_construct(FUN_0017c778(0x18), arg1, (s32) arg2);
    case 0x10:
    case 0x29:
    case 0x2A:
        return MachineGunEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0xE:
        return BrainiacLightningBallEffect_construct(FUN_0017c778(0x58), arg1, arg2);
    case 0x8:
        return IceShardBlastEffect_construct(FUN_0017c778(0x30), arg1, arg2);
    case 0xB:
        return IceShardBlastEffect_construct(FUN_0017c778(0x30), arg1, arg2);
    case 0xC:
        return IceShardBlastEffect_construct(FUN_0017c778(0x30), arg1, arg2);
    case 0xD:
        return IceShardBlastEffect_construct(FUN_0017c778(0x30), arg1, arg2);
    case 0x6:
        return QueenBeeDronePistolEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x11:
        return QueenBeeGoopShot_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x12:
        return ElectricArcEffect_construct(FUN_0017c778(0x18), arg1, arg2, 1);
    case 0x13:
        return ElectricArcEffect_construct(FUN_0017c778(0x18), arg1, arg2, 2);
    case 0x14:
        return RobotBlastProjectileEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x15:
        return SonicAttackEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x16:
        return RoboMissleEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x17:
        return StickyLoogieEffect_construct(FUN_0017c778(0x18), arg1, arg2);
    case 0x18:
        return StickyLougieDebris_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x19:
        return AcidVomitEffect_construct(FUN_0017c778(0x18), arg1, arg2);
    case 0x1A:
        return TBoySporeEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x1B:
        return FHeadMouthEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x1C:
        return GGroddScepterEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x1D:
        return WatchTowerMissile_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x1E:
        return WhiteMartianPistolParticleEffect_construct(FUN_0017c778(0x18), arg1, (s32) arg2);
    case 0x1F:
        return WhiteMartianPistolParticleEffect_construct(FUN_0017c778(0x18), arg1, (s32) arg2);
    case 0x23:
        return GorilliaShockRifleEffect_construct(FUN_0017c778(0x1C), arg1, 1, arg2);
    case 0x24:
        return ParademonProjectileEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x25:
        return DarkSeidSoldierProjectileEffect_construct(FUN_0017c778(0x54), arg1, arg2, 0);
    case 0x26:
        return GorilliaShockRifleEffect_construct(FUN_0017c778(0x1C), arg1, 0, arg2);
    case 0x27:
        return DarkSeidSoldierProjectileEffect_construct(FUN_0017c778(0x54), arg1, arg2, 1);
    case 0x28:
        return WallGunProjectileEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x2C:
        return NormalArrowEffect_construct(FUN_0017c778(0x18), arg1, arg2);
    case 0x2B:
        return PsychicPulseEffect_construct(FUN_0017c778(0x24), arg1, arg2);
    case 0x2D:
        return ExplodingArrowEffect_construct(FUN_0017c778(0x1C), arg1, arg2);
    case 0x2E:
        return RainingArrowEffect_construct(FUN_0017c778(0x30), arg1, arg2);
    case 0x2F:
        return FireArrowEffect_construct(FUN_0017c778(0x58), arg1, arg2);
    case 0x30:
        return ShockArrowEffect_construct(FUN_0017c778(0x5C), arg1, arg2);
    case 0x31:
        return BatarangEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    case 0x32:
        return HomingBatarangEffect_construct(FUN_0017c778(0x1C), arg1, arg2);
    case 0x33:
        return WaterboltEffect_construct(FUN_0017c778(0x4C), arg1, arg2);
    case 0x34:
        return WhirlpoolEffect_construct(FUN_0017c778(0x14C), arg1, arg2);
    case 0x35:
        return MindControlEffect_construct(FUN_0017c778(0x54), arg1, arg2);
    case 0x36:
        return PlasmaBoltEffect_construct(FUN_0017c778(0x8C), arg1, arg2);
    case 0x37:
        return RapidFireEffect_construct(FUN_0017c778(0x18), arg1, arg2);
    case 0x38:
        return BullseyeEffect_construct(FUN_0017c778(0x20), arg1, arg2);
    case 0x39:
        return MaceThrowEffect_construct(FUN_0017c778(0x1C), arg1, arg2);
    case 0x20:
        return GuardianLauncherEffect_construct(FUN_0017c778(0x4C), arg1, arg2);
    case 0x21:
        return GuardianHomingEffect_construct(FUN_0017c778(0x4C), arg1, arg2);
    case 0x3A:
        return KeyRapidFireEffect_construct(FUN_0017c778(0x14), arg1, arg2);
    default:
        return GenericProjectileEffect_construct(FUN_0017c778(0x14), arg1, 0);
    }
}
