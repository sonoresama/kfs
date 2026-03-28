FROM debian:latest

RUN apt update && apt install grub2 xorriso nasm binutils make gcc -y

WORKDIR /volumes

CMD [ "make", "re" ]