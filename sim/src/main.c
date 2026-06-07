#include <common.h>
#include <memory.h>
#include <cpu.h>

uint8_t *mem = NULL;

int debug_mode;

int main(int argc, char *argv[]){
    debug_mode = 0;

    if (argc >= 3 && strcmp(argv[2], "-d") == 0) {
        debug_mode = 1;
    }

    mem = (uint8_t *)malloc(MEM_SIZE);
    check_mem(mem);
    memset(mem, 0, MEM_SIZE);
    load_image(argv[1]);
    init_cpu();
    cpu_exec();
    free(mem);
    return 0;

error:
    if(mem) free(mem);
    return -1;
}
