SIM = sim/build/Simulator
TARGET = test/build/$(T).bin

DEBUG ?= 0

ifeq ($(DEBUG),1)
    DEBUG_FLAG = -d
else
    DEBUG_FLAG =
endif

all:
	@echo "-------Build Simulator-------"
	@$(MAKE) -C sim
	@echo "-------Build Test-------"
	@$(MAKE) -C test T=$(T)
	@echo "-------Start Simulation-------"
	@$(SIM) $(TARGET) $(DEBUG_FLAG) 

clean:
	@$(MAKE) -C sim clean
	@$(MAKE) -C test clean

.PHONY: clean all