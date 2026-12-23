CC ?= cc
CFLAGS ?= -O3 -ffast-math -Wall -Wextra -Werror
.PHONY: check preview clean
tideglass: src/sea.c
	$(CC) $(CFLAGS) $< -lm -o $@
preview: tideglass
	./tideglass --preview > preview.ppm
check: preview
	python3 -c 'from pathlib import Path; data=Path("preview.ppm").read_bytes(); header=b"P6\n1920 1080\n255\n"; assert data.startswith(header) and len(data)==len(header)+1920*1080*3 and len(set(data[len(header):]))>50'
	bash -n tools/install.sh
	bash -n pip/install.sh
	python3 pip/test.py
	python3 -m py_compile tools/*.py
clean:
	rm -f tideglass preview.ppm
