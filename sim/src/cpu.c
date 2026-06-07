#include <common.h>
#include <decode.h>
#include <memory.h>

CPU_state cpu = {};
static int running = 1;
extern int debug_mode;

void init_cpu(){
    cpu.pc = MEM_BASE;
    cpu.reg[0] = 0;
    cpu.mtvec = 0;
    cpu.mepc = 0;
    cpu.mstatus = 0;
    cpu.mcause = 0;
}


static void exec_once(){
    Decode s;
    s.pc   = cpu.pc;
    s.inst = inst_fetch(s.pc);
    s.snpc = s.pc + 4;
    decode_exec(&s);
    cpu.pc = s.dnpc;
}

void cpu_exec(){
    int exec_n = 0;

    while(running){
        while (debug_mode && exec_n == 0) {
            char cmd[32];

            printf("(sim) ");
            scanf("%s", cmd);

            // help
            if (strcmp(cmd, "help") == 0) {
                printf("help           - Show help\n");
                printf("c              - Continue\n");
                printf("q              - Quit\n");
                printf("si N           - Step N instructions\n");
                printf("info r         - Show registers\n");
                printf("x N ADDR       - Examine memory\n");
            }

            // continue
            else if (strcmp(cmd, "c") == 0) {
                debug_mode = 0;
                break;
            }

            // quit
            else if (strcmp(cmd, "q") == 0) {
                running = 0;
                goto out;
            }

            // si [N]
            else if (strcmp(cmd, "si") == 0) {
                scanf("%d", &exec_n);

                break;
            }

            // info r
            else if (strcmp(cmd, "info") == 0) {
                char sub[32];
                scanf("%s", sub);

                if (strcmp(sub, "r") == 0) {
                    for (int i = 0; i < 32; i++) {
                        printf("x%-2d = 0x%016lx\n", i, cpu.reg[i]);
                    }
                    printf("pc  = 0x%016lx\n", cpu.pc);
                }
            }

            // x N ADDR
            else if (strcmp(cmd, "x") == 0) {
                int n;
                uint64_t addr;

                scanf("%d %lx", &n, &addr);

                for (int i = 0; i < n; i++) {
                    uint32_t val = mem_read(addr + i * 4, 4);
                    printf("0x%lx: 0x%08x\n", addr + i * 4, val);
                }
            }

            else {
                printf("Unknown command\n");
            }
        }

        if (debug_mode) {
            exec_n--;
        }

        exec_once();
    }

    out:
    return;
}

void halt_trap(uint64_t pc, uint64_t code){
    if(code){
        printf(ANSI_FMT("HIT BAD TRAP!\n", ANSI_FG_RED));
    }else{
        printf(ANSI_FMT("HIT GOOD TRAP!\n", ANSI_FG_GREEN));
    }
    log_info("Program ended at pc %08lx, with exit code %ld.", pc, code);
    running = 0;
}
