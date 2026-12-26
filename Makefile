CXX ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -Werror
PYTHON ?= python3
ARDUINO_CLI ?= arduino-cli
FQBN ?= arduino:avr:uno
SKETCHES := SensorSerial LcdMeter PwmPreview ButtonCounter AnalogAlarm

.PHONY: all test test-cpp test-py sketches clean

all: alarm-test button-test

alarm-test: tests/alarm.cpp AnalogAlarm/Alarm.h
	$(CXX) $(CXXFLAGS) $< -o $@

button-test: tests/button.cpp ButtonCounter/Debouncer.h
	$(CXX) $(CXXFLAGS) $< -o $@

test-cpp: alarm-test button-test
	./alarm-test
	./button-test

test-py:
	$(PYTHON) -m unittest -v test_summarize.py

test: test-cpp test-py

sketches:
	for sketch in $(SKETCHES); do $(ARDUINO_CLI) compile --fqbn $(FQBN) "$$sketch"; done

clean:
	rm -rf alarm-test button-test __pycache__
