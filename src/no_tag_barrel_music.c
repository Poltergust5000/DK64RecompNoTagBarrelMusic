#include "modding.h"
#include "functions.h"
#include "variables.h"
#include "recomputils.h"

//these variables are all just copy pasted right from code_6710.c so the playSong function below can run
extern s16 D_global_asm_807458DC[]; //code_6710:8
extern f32 D_global_asm_807458F4[]; //code_6710:23
extern u8 D_global_asm_80745924[]; //code_6710:24
extern u16 D_global_asm_80745658[]; //code_6710:5
typedef struct { //code_6710:26-28
    s32 unk0[12];
} Struct8074593C;
extern Struct8074593C D_global_asm_8074593C[]; //code_6710:30

RECOMP_PATCH void playSong(MUSIC_E song, f32 arg1) { //this is the normal function that handles changing the current BGM
    u8 i;
    u8 temp_v0;
	
	//added if branch that ends the function prematurely if the queued 'song' is the tag barrel BGM
    if (song == MUSIC_101_TAG_BARREL_ALL_OF_THEM) {
        return;
    }

	//Otherwise, normal playSong function resumes
    temp_v0 = func_global_asm_8060245C(song);
    if (song != MUSIC_0_SILENCE) {
        s32 temp = D_global_asm_807458DC[temp_v0];
        if (song != temp || (D_global_asm_80745658[song] & 0x200)) {
            D_global_asm_807458DC[temp_v0] = song;
            D_global_asm_807458F4[temp_v0] = arg1;
            D_global_asm_80745924[temp_v0] = 0;
            for (i = 0; i < 4; i++) {
                D_global_asm_8074593C[i].unk0[temp_v0] = 0;
            }
        }
    }
}