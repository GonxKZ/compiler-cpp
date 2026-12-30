# Runs a program for Windows on Linux. run.sh uses it.
FROM debian:trixie-20261218-slim@sha256:faa19aad47c2bab02ff384beff2e98af8a452d6a089015a639b502e123d48979

RUN apt-get update \
    && apt-get install --yes --no-install-recommends \
        wine=10.0~repack-6 \
        wine64=10.0~repack-6 \
    && rm --recursive /var/lib/apt/lists/*

RUN useradd --create-home --uid 10001 wine
USER 10001
WORKDIR /home/wine

# Without the second one, Wine complains of a folder for windows that this program will not open.
ENV WINEDEBUG=-all XDG_RUNTIME_DIR=/home/wine
# This makes the C: drive, which takes a while. Each container starts with a copy of it.
RUN wineboot --init && wineserver --wait

# The program comes through the standard input, so the container sees no folder of the computer.
# run.sh can be killed without the container knowing: this is why it also has a time limit.
ENTRYPOINT ["sh", "-c", "cat > program.exe && exec timeout --signal KILL 120 wine program.exe \"$@\"", "sh"]
