FROM debian:12.2 as builder

RUN apt-get update -qq \
 && apt-get install -qqy build-essential cmake 

RUN apt-get install -qqy libgl1-mesa-dev libxext-dev

COPY . /src

RUN mkdir /build \
 && cmake -DCMAKE_BUILD_TYPE=Release -S /src -B /build \
 && cmake --build /build

FROM debian:12.2 

RUN apt-get update -qq \
 && apt-get install -qqy libsdl2-2.0-0 mesa-utils

COPY --from=builder /build /app
WORKDIR /app
#ENTRYPOINT [ "bash", "-c", "glxinfo -B" ]
ENTRYPOINT [ "/app/topgun" ]
#ENTRYPOINT [ "glxgears" ]
#ENTRYPOINT [ "bash", "-c", "find /app" ]
