#!/usr/bin/env python3
"""Lista os exemplos do curso que devem ser compilados, em JSON.

Uso:
  listar_exemplos.py              todos os exemplos
  listar_exemplos.py --base REF   somente os exemplos alterados desde REF
  listar_exemplos.py --filtro I2C somente os caminhos que começam com I2C
"""
import argparse
import json
import re
import subprocess
from pathlib import Path

CHIP_PADRAO = "esp32s2"  # Franzininho WiFi LAB01

# Exemplos que não funcionam no ESP32-S2 e não têm sdkconfig versionado
CHIP_POR_CAMINHO = {
    "Bluetooth/": "esp32",
    "ULP/ulp_fsm/ulp_adc": "esp32",
}


def git(*args):
    return subprocess.check_output(["git", *args], text=True).splitlines()


def chip(pasta, versionados):
    for nome in ("sdkconfig", "sdkconfig.defaults"):
        arquivo = f"{pasta}/{nome}"
        if arquivo in versionados:
            achado = re.search(r'^CONFIG_IDF_TARGET="(\w+)"', Path(arquivo).read_text(errors="replace"), re.M)
            if achado:
                return achado.group(1)
    for prefixo, alvo in CHIP_POR_CAMINHO.items():
        if pasta.startswith(prefixo):
            return alvo
    return CHIP_PADRAO


parser = argparse.ArgumentParser()
parser.add_argument("--base")
parser.add_argument("--filtro", default="")
opcoes = parser.parse_args()

versionados = set(git("-c", "core.quotePath=false", "ls-files"))
pastas = sorted(
    str(Path(a).parent)
    for a in versionados
    if a.endswith("/CMakeLists.txt")
    and "managed_components/" not in a
    and re.search(r"^\s*project\s*\(", Path(a).read_text(errors="replace"), re.M)
)

if opcoes.base:
    alterados = git("-c", "core.quotePath=false", "diff", "--name-only", f"{opcoes.base}...HEAD")
    # Mudou a própria verificação: compila tudo
    if not any(a.startswith(".github/") for a in alterados):
        pastas = [p for p in pastas if any(a.startswith(p + "/") for a in alterados)]

pastas = [p for p in pastas if p.startswith(opcoes.filtro)]
print(json.dumps([{"pasta": p, "chip": chip(p, versionados)} for p in pastas]))
