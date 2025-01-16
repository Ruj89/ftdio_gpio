FROM ubuntu:24.10
RUN apt update
RUN apt install -y git sudo cmake build-essential man-db unminimize
RUN yes | unminimize
COPY --from=docker:dind /usr/local/bin/docker /usr/local/bin/
RUN addgroup developer && \
    useradd -rm -d /home/developer -s /bin/bash -g developer -G developer developer
RUN echo "developer ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/developer && \
    chmod 0440 /etc/sudoers.d/developer
USER developer
WORKDIR /home/developer