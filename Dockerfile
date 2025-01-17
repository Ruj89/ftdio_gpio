FROM ubuntu:24.10

ARG DEBIAN_FRONTEND=noninteractive
RUN apt update
RUN apt install -y git sudo build-essential cmake pkg-config man-db unminimize
COPY --from=docker:dind /usr/local/bin/docker /usr/local/bin/

RUN yes | unminimize
RUN echo "ubuntu ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/ubuntu && \
    chmod 0440 /etc/sudoers.d/ubuntu
USER ubuntu
WORKDIR /home/ubuntu

RUN sudo apt install -y libusb-1.0-0-dev \
        libconfuse-dev \
        libboost-all-dev
RUN sudo apt install cmake