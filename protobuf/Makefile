SHELL := /bin/bash

IMAGE_NAME = "rvolosatovs/protoc"
IMAGE_TAG = "4.0"

PROTO_FOLDER = proto
PROTO_FILES := $(shell cd ${PROTO_FOLDER} && find . -name *.proto)
NANOPB := $(shell pwd)/nanopb/generator/protoc
PROTO_OUTPUT := $(shell pwd)/generated

.PHONY: protobuf
protobuf: protobuf_c protobuf_go protobuf_python protobuf_csharp
	@echo "All done! :)"

clean:
	@rm -rf $(PROTO_OUTPUT)

protobuf_go:
	@echo "Generating Go protobuf definitions"
	@mkdir -p $(PROTO_OUTPUT)/go
	@cd ${PROTO_FOLDER} && mkdir -p tmp && \
	for file in $(PROTO_FILES) ; do \
		echo "  Reading $${file}" ; \
		docker run --rm -v $$(pwd):$$(pwd) -w $$(pwd) -u $$(id -u):$$(id -g) ${IMAGE_NAME}:${IMAGE_TAG} --go_out=paths=source_relative:tmp -I. $$file ; \
	done
	@rm -rf $(PROTO_OUTPUT)/go/* && mv ${PROTO_FOLDER}/tmp/* $(PROTO_OUTPUT)/go && rm -rf ${PROTO_FOLDER}/tmp

protobuf_csharp:
	@echo "Generating C# protobuf definitions"
	@mkdir -p $(PROTO_OUTPUT)/csharp
	@cd ${PROTO_FOLDER} && mkdir -p tmp && \
	for file in $(PROTO_FILES) ; do \
		echo "  Reading $${file}" ; \
		docker run --rm -v $$(pwd):$$(pwd) -w $$(pwd) -u $$(id -u):$$(id -g) ${IMAGE_NAME}:${IMAGE_TAG} --csharp_out=tmp --csharp_opt=base_namespace=BluetoothLEExplorer -I. $$file ; \
	done
	@rm -rf $(PROTO_OUTPUT)/csharp/* && mv ${PROTO_FOLDER}/tmp/* $(PROTO_OUTPUT)/csharp && rm -rf ${PROTO_FOLDER}/tmp

protobuf_python:
	@echo "Generating Python protobuf definitions"
	@mkdir -p $(PROTO_OUTPUT)/python
	@cd ${PROTO_FOLDER} && mkdir -p tmp && \
	for file in $(PROTO_FILES) ; do \
		echo "  Reading $${file}" ; \
		docker run --rm -v $$(pwd):$$(pwd) -w $$(pwd) -u $$(id -u):$$(id -g) ${IMAGE_NAME}:${IMAGE_TAG} --python_out=tmp -I. $$file ; \
	done
	@rm -rf $(PROTO_OUTPUT)/python/* && mv ${PROTO_FOLDER}/tmp/* $(PROTO_OUTPUT)/python && rm -rf ${PROTO_FOLDER}/tmp


protobuf_c:
	@echo "Generating Nanopb protobuf definitions"
	@mkdir -p $(PROTO_OUTPUT)/c
	@# TODO: replace nanopb gitsub repo with a docker image 
	@git submodule update --init --recursive
	@python3 -m venv .venv && \
	source .venv/bin/activate && \
	pip3 install -r requirements.txt && \
	cd $(PROTO_FOLDER) && \
	for file in $(PROTO_FILES) ; do \
		echo "  Reading $${file}" ; \
		$(NANOPB) --nanopb_out=$(PROTO_OUTPUT)/c $${file} ; \
	done && \
	deactivate

	@for lib_files in "pb_common.c" "pb_common.h" "pb_decode.c" "pb_decode.h" "pb_encode.c" "pb_encode.h" "pb.h"; do \
    	cp nanopb/$$lib_files $(PROTO_OUTPUT)/c ; \
	done

bootstrap:
	@cd .. && git submodule update --init

get_latest_tag:
	@git describe --tags --abbrev=0

# USAGE: make release tag=<vx.x.x> msg="some msg"
release:
	@git tag -a $(tag) -m "$(msg)" && git push --tags
