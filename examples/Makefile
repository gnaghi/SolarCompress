# make         : builds every example, each one in its own directory
# make clean
DIRS := tools basics $(patsubst %/Makefile,%,$(wildcard games/*/Makefile))

all clean:
	@for d in $(DIRS); do $(MAKE) -C $$d $@ || exit 1; done

.PHONY: all clean
