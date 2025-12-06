SHELL := /bin/bash

WORK_DIR = $(shell pwd)

.PHONY: c_demo
c_demo:
	@mkdir -p build && cp -r ../../generated/c/* build/ && cp demo.c build/
	@cd build && gcc -I ${WORK_DIR}/build demo.c pb_common.c pb_encode.c pb_decode.c \
	common/common.pb.c common/constants.pb.c \
	services/dose_manager.pb.c services/event.pb.c \
	CA0101001/CA0101001.pb.c \
	CA0103001/CA0103001.pb.c \
	&& ./a.out && cd ..
	@rm -r build
