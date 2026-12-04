# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.13)

include(pico-sdk/pico_sdk_init.cmake)

project(pico_uart_bridge)

if (NOT PICO_BOARD)
	set(PICO_BOARD pico CACHE STRING "Target board")
endif()

# GPIO of an on-board WS2812 RGB LED used as an activity indicator
# (red = TX, green = RX). Leave empty to use the plain LED on GP25.
# Enabled by default for the Waveshare RP2350-Zero (GP16).
set(WS2812_PIN "" CACHE STRING "GPIO connected to a WS2812 LED (empty = disabled)")
if (PICO_BOARD STREQUAL "waveshare_rp2350_zero" AND WS2812_PIN STREQUAL "")
	set(WS2812_PIN 16)
endif()

pico_sdk_init()

add_executable(uart_bridge uart-bridge.c usb-descriptors.c)

target_include_directories(uart_bridge PUBLIC
	./
	pico-sdk/lib/tinyusb/src)

target_link_libraries(uart_bridge
	hardware_flash
	pico_multicore
	pico_stdlib
	tinyusb_device)

if (NOT WS2812_PIN STREQUAL "")
	message(STATUS "WS2812 activity LED enabled on GP${WS2812_PIN}")
	pico_generate_pio_header(uart_bridge ${CMAKE_CURRENT_LIST_DIR}/ws2812.pio)
	target_sources(uart_bridge PRIVATE ws2812.c)
	target_compile_definitions(uart_bridge PRIVATE WS2812_PIN=${WS2812_PIN})
	target_link_libraries(uart_bridge
		hardware_clocks
		hardware_pio)
endif()

pico_add_extra_outputs(uart_bridge)
