PREFIX ?= /usr/local
INCS    = -I/usr/include
LIBS    = -L/usr/lib
CFLAGS  = -Wall -Wextra -O3 -fomit-frame-pointer ${INCS}
LDFLAGS = ${LIBS}
OBJ     = lf.o
BIN		= lf

all: ${BIN}
lf: ${OBJ}
	$(CC) -o $@ ${OBJ} ${LDFLAGS}
%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@
clean:
	rm -f ${BIN} ${OBJ}
install: all
	mkdir -p ${DESTDIR}${PREFIX}/bin
	cp -f lf ${DESTDIR}${PREFIX}/bin/lf
	chmod 755 ${DESTDIR}${PREFIX}/bin/lf

uninstall:
	rm -f ${DESTDIR}${PREFIX}/bin/lf

.PHONY: all clean install uninstall
