#pragma once

#include <stdint.h>

namespace offsets {
	typedef const uint64_t offset;

	namespace globals {
		offset base_networkable = 0xBFF6278;
		offset il2cpp_handle_base = 0xC2EBD80;
		offset TOD_Sky_TypeInfo = 0xBFE95F0;
		offset MainCamera_TypeInfo = 0xC024498;

		offset networkable_chain_1 = 0xB8;
		offset networkable_chain_2 = 0x8;
		offset networkable_chain_3 = 0x10;
		offset object_directory = 0x18;
		offset client_entities = 0x8;

		offset camera_chain_1 = 0xB8;
		offset camera_chain_2 = 0x38;
		offset camera_chain_3 = 0x10;
	}

	namespace BasePlayer {
		offset inventoryValue = 0x650;               // PlayerInventory
		offset movement = 0x340;                     // BaseMovement
		offset currentTeam = 0x430; 	             // ulong
		offset weaponMoveSpeedScale = 0x630;         // float
		offset playerFlags = 0x558;                  // BasePlayer.Flags
		offset eyesValue = 0x580;                    // PlayerEyes
		offset input = 0x330;                        // PlayerInput
		offset cachedProtection = 0x4E8;             // ProtectionProperties
		offset blueprints = 0x590;                   // PlayerBlueprints
		offset metabolism = 0x3E0;                   // PlayerMetabolism
		offset modifiers = 0x478;                    // PlayerModifiers
		offset disabledHeldEntity = 0x3F8;           // HeldEntity
		offset collision = 0x20;                    // BaseCollision
		offset _lookingAt = 0x4F8;                   // GameObject
		offset currentViewMode = 0x370;              // BasePlayer.CameraMode
		offset _displayName = 0x498;                 // string
		offset petEntity = 0x4B8;                    // BaseEntity
		offset gestureViewModel = 0x218;             // ViewModel
		offset fallDamageEffect = 0x548;             // GameObjectRef
		offset equippingBlocked = 0x644;             // bool
		offset eggVision = 0x648;                    // float
		offset drownEffect = 0x550;                  // GameObjectRef
		offset clothingWaterSpeedBonus = 0x63C;      // float
		offset clothingMoveSpeedReduction = 0x638;   // float
		offset clothingBlocksAiming = 0x634;         // bool
		offset clothingAccuracyBonus = 0x640;        // float
		offset clActiveItem = 0x460;                 // float
		offset material = 0x8;           // ViewModel -> SkinnedMultiMesh -> material
		offset playerModel = 0x528; // verify
		offset position = 0x1D8;
	}


	namespace PlayerMetabolism {
		offset health = 0x23C;				 // float
	}

	namespace PlayerInventory {
		offset invBelt = 0x28;						  // ItemContainer
	}

	namespace Item {
		offset uid = 0x28; 							  // ulong
		offset info = 0x88;							  // ItemDefinition
		offset object = 0x68;						  // %3e5e7ea55c7d69d9fff9e8353a46c0abd720410e -> BaseEntity
	}

	namespace Material {
		offset color = 0x18;              // Material color RGBA
		offset shader = 0x60;             // Shader ptr (optional)
	}

	namespace ItemContainer {
		offset availableSlots = 0x58;                 // List<ItemSlot>
		offset itemList = 0x50;						  // List<Item>
	}

	namespace RecoilProperties {
		offset recoilYawMin = 0x18;                  // float
		offset recoilYawMax = 0x1C;                  // float
		offset recoilPitchMin = 0x20;                // float
		offset recoilPitchMax = 0x24;                // float
		offset timeToTakeMin = 0x28;                 // float
		offset timeToTakeMax = 0x2C;                 // float
		offset ADSScale = 0x30;                      // float
		offset movementPenalty = 0x34;               // float
		offset clampPitch = 0x38;                    // float
		offset pitchCurve = 0x40;                    // AnimationCurve
		offset yawCurve = 0x48;                      // AnimationCurve
		offset useCurves = 0x50;                     // bool
		offset curvesAsScalar = 0x51;                // bool
		offset shotsUntilMax = 0x54;                 // int
		offset maxRecoilRadius = 0x58;               // float
		offset overrideAimconeWithCurve = 0x5C;      // bool
		offset aimconeCurveScale = 0x60;             // float
		offset aimconeCurve = 0x348;                  // AnimationCurve
		offset aimconeProbabilityCurve = 0x70;       // AnimationCurve
		offset ammoAimconeScaleMultiProjectile = 0x78; // float
		offset ammoAimconeScaleSingleProjectile = 0x7C; // float
		offset newRecoilOverride = 0x80;              // RecoilProperties
	}


	namespace BaseProjectile {
		offset recoil = 0x340;                        // RecoilProperties
		offset PrimaryMagazine = 0x340;
		offset automatic = 0x2D8;
		offset currentBurst = 0x3E8;
		offset isBurstWeapon = 0x372;
		offset internalBurstRecoilScale = 0x378;
		offset internalBurstFireRateScale = 0x37C;
		offset internalBurstAimConeScale = 0x380;
		offset viewModel = 0x218; // not in il2cpp  not updated 
		offset is_reloading = 0x3B8;
		offset reloadDuration = 0x310;
	}
}