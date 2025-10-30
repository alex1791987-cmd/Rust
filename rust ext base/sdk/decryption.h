#pragma once
#include "../globals.h"
#include "offset.h"

#include "minwindef.h"
#include "../timeless.h"
#define TEST_BITD(value, bit) ((value) & (1U << (bit)))
#define LODWORD(x) (*((uint32_t*)&(x)))


namespace decryption {
    inline uint64_t Il2cppGetHandle(int32_t ObjectHandleID) {
        uint64_t rdi_1 = ObjectHandleID >> 3;
        uint64_t offset = (ObjectHandleID & 7) - 1;
        uint64_t baseAddr = globals->game_assembly + offsets::globals::il2cpp_handle_base + offset * 0x28;
        uint32_t limit = m.read<uint32_t>(baseAddr + 0x10);

        if (rdi_1 >= limit) return 0;

        uintptr_t objAddr = m.read<uintptr_t>(baseAddr);
        if (!objAddr) return 0;

        uint32_t bitMask = m.read<uint32_t>(objAddr + ((rdi_1 >> 5) << 2));
        if (!(bitMask & (1 << (rdi_1 & 0x1f)))) return 0;

        uintptr_t ObjectArray = m.read<uintptr_t>(baseAddr + 0x8) + (rdi_1 << 3);
        return m.read<uint8_t>(baseAddr + 0x14) > 1 ? m.read<uintptr_t>(ObjectArray) : ~m.read<uint32_t>(ObjectArray);
    }

    inline __int64 decrypt_base_networkable(__int64 base_networkable)
    {
        uint64_t rax = m.read<uint64_t>(base_networkable + 0x18);
        uint64_t* rdx = &rax;
        uint32_t r8d = 0x2;
        uint32_t eax = 0;
        uint32_t ecx = 0;
        do {
            ecx = *(uint32_t*)rdx; // mov ecx,[rdx]
            eax = *(uint32_t*)rdx; // mov eax,[rdx]
            rdx = (uint64_t*)((uint8_t*)rdx + 4); // lea rdx,[rdx+4]
            ecx >>= 0xA; // shr ecx,0Ah
            eax <<= 0x16; // shl eax,16h
            eax |= ecx; // or eax,ecx
            eax += 0xC7A32CE6; // add eax,0C7A32CE6h
            ecx = eax; // mov ecx,eax
            ecx >>= 0x1E; // shr ecx,1Eh
            eax *= 4; // lea eax,[rax*4]
            ecx |= eax; // or ecx,eax
            *((uint32_t*)rdx - 1) = ecx; // mov [rdx-4],ecx
            r8d -= 1; // add r8d,0FFFFFFFFh
        } while (r8d);
        return Il2cppGetHandle(rax);
    }

    inline __int64 decrypt_base_networkable_list(__int64 base_networkable_list)
    {
        uint64_t rax = m.read<uint64_t>(base_networkable_list + 0x18);
        uint64_t* rdx = &rax;
        uint32_t r8d = 0x2;
        uint32_t eax, ecx, edx;

        do {
            eax = *(uint32_t*)(rdx);
            rdx = (uint64_t*)((uint8_t*)rdx + 0x4);
            eax = eax + 0x46059F5F;
            ecx = eax;
            eax = eax << 0x1F;
            ecx = ecx >> 0x1;
            ecx = ecx | eax;
            ecx = ecx ^ 0x20A4ECF6;
            eax = ecx;
            ecx = ecx << 0x15;
            eax = eax >> 0xB;
            eax = eax | ecx;
            *((uint32_t*)rdx - 1) = eax;
            --r8d;
        } while (r8d);
        return Il2cppGetHandle(rax);
    }

    inline __int64 decrypt_player_eyes(__int64 player_eyes)
    {
        uint64_t rax = m.read<uint64_t>(player_eyes + 0x18);
        uint64_t* rdx = &rax;
        uint32_t r8d = 0x2;
        uint32_t eax, ecx, edx;

        do {
            eax = *(uint32_t*)(rdx);
            rdx = (uint64_t*)((uint8_t*)rdx + 0x4);
            eax = eax + 0x46059F5F;
            ecx = eax;
            eax = eax << 0x1F;
            ecx = ecx >> 0x1;
            ecx = ecx | eax;
            ecx = ecx ^ 0x20A4ECF6;
            eax = ecx;
            ecx = ecx << 0x15;
            eax = eax >> 0xB;
            eax = eax | ecx;
            *((uint32_t*)rdx - 1) = eax;
            --r8d;
        } while (r8d);
        return Il2cppGetHandle(rax);
    }


    inline __int64 decrypt_player_inventory(__int64 player_inventory) {
        uint64_t rax = m.read<uint64_t>(player_inventory + 0x18);
        uint64_t* rdx = &rax;
        uint32_t r8d = 0x2;
        uint32_t eax, ecx, edx;

        do {
            ecx = *(uint32_t*)(rdx);
            rdx = (uint64_t*)((uint8_t*)rdx + 0x4);
            ecx = ecx + 0x7FA64205;
            ecx = ecx ^ 0x49D01BA8;
            eax = ecx;
            ecx = ecx << 0x13;
            eax = eax >> 0xD;
            eax = eax | ecx;
            *((uint32_t*)rdx - 1) = eax;
            --r8d;
        } while (r8d);
        return Il2cppGetHandle(rax);
    }

    inline __int64 decrypt_cl_active_item(uint64_t cl_active_item_address) {
        uint64_t rsp = cl_active_item_address;
        uint64_t* rdx = &rsp;
        uint32_t r8d = 0x2;
        uint32_t eax, ecx, edx;

        do {
            eax = *(uint32_t*)(rdx);
            rdx = (uint64_t*)((uint8_t*)rdx + 0x4);
            eax = eax + 0x797641C4;
            ecx = eax;
            eax = eax << 0x12;
            ecx = ecx >> 0xE;
            ecx = ecx | eax;
            ecx = ecx ^ 0xF7AE84B8;
            *((uint32_t*)rdx - 1) = ecx;
            --r8d;
        } while (r8d);
        return rsp;
    }
}