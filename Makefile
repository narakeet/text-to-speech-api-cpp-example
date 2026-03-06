DOCKER_IMAGE_NAME ?= gcc:14
MAKE_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
DOCKER_RUN := docker run --rm -v $(MAKE_DIR):/work -w /work -e NARAKEET_API_KEY
RUN := $(DOCKER_RUN) $(DOCKER_IMAGE_NAME)

run:
	$(RUN) sh -c "apt-get update -qq && apt-get install -y -qq libcurl4-openssl-dev > /dev/null 2>&1 && g++ -o tts tts.cpp -lcurl && ./tts"


