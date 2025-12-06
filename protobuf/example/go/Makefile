SHELL := /bin/bash

.PHONY: go_demo
go_demo:
	$(eval BRANCH := $(shell git rev-parse --abbrev-ref HEAD))
	@export GOPRIVATE="gitlab.com/svensson" && go get gitlab.com/svensson/common/common-device-data-models.git@$(BRANCH)
	@go build && ./demo
	@rm demo