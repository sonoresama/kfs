#!/bin/sh

set -e

apt update && apt install -y vim curl xorriso grub2 mtools

grub-mkrescue -o kernel.iso iso/
