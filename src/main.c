#include <stdint.h>
#include "xil_io.h"
#include "xil_cache.h"
#include "xil_printf.h"
#include "variableDefine.h"
#include "sleep.h"

int main() {
    // Xil_DCacheDisable();
    
    xil_printf("Reader: Waiting for Writer...\n");
    // while (Xil_In32(OCM_FLAG_ADDR) != STATE_WRITE_DONE) {
    //     xil_printf("i think it is deadlock: \n");
    // }
    usleep(10000);
    
    __asm__ volatile ("dmb sy");

    uint32_t errors = 0;
    uint32_t cnt = 0;
    for (uint32_t i = 0; i < 100U; i += 4) {
        uint32_t v = cnt & 0xFF;
        uint32_t expected = (v << 24) | (v << 16) | (v << 8) | v;
        uint32_t real = Xil_In32(OCM_DATA_ADDR + i);
        
        if (expected != real) {
            xil_printf("Get the error : Expected %08x , GetVaule : %08x\n",expected,real);
            errors++;
        }
        else{
            xil_printf("Yay: Expected %08x , GetVaule : %08x \n",expected,real);
        }
        cnt++;
    }

    xil_printf("Reader: Done. Errors: %u\n", errors);

    Xil_Out32(OCM_FLAG_ADDR, STATE_READ_DONE);
    
    return 0;
}