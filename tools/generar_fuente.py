"""Regeneración opcional de bito_fuente.h con Python 3 y Pillow 11.3.
El sketch usa el resultado en flash: no necesita Python ni acceso a red.
"""
import base64
import hashlib
import io
import tarfile
import urllib.request
from pathlib import Path

from PIL import Image, ImageFont

ROOT = Path(__file__).resolve().parents[1]
URL = "https://registry.npmjs.org/@expo-google-fonts/nunito/-/nunito-0.4.2.tgz"
SHA512 = "1KCWphw/I2ugqfs9iRHUCkPTnomNgGPtF4AvqVquoEKxr0EL+mcLNLgeixsslbaSFevRR6/KJAE3sc8g0VaY0Q=="

with urllib.request.urlopen(URL, timeout=60) as response:
    data = response.read()
if hashlib.sha512(data).digest() != base64.b64decode(SHA512):
    raise ValueError("Paquete de fuente inesperado")
with tarfile.open(fileobj=io.BytesIO(data), mode="r:gz") as package:
    ttf = package.extractfile("package/800ExtraBold/Nunito_800ExtraBold.ttf").read()
    license_text = package.extractfile("package/LICENSE_FONT").read()

LETRAS = (" ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
          ".,:;¡!¿?…-áéíóúÁÉÍÓÚñÑüÜ")
TIPO = """struct GlifoBito {
  char utf8[4];
  uint16_t offset;
  int8_t x, y;
  uint8_t ancho, alto, avance;
};
"""


def generar(tamano, sufijo, archivo, previo, letras=LETRAS):
    font = ImageFont.truetype(io.BytesIO(ttf), tamano)
    pixels = bytearray()
    glyphs = []
    for char in letras:
        mask, (x, y) = font.getmask2(char, mode="L", anchor="ls")
        image = Image.frombytes("L", mask.size, bytes(mask))
        box = image.getbbox() or (0, 0, 0, 0)
        image = image.crop(box)
        glyphs.append(f'  {{"{char}", {len(pixels)}, {x + box[0]}, {y + box[1]}, '
                      f'{image.width}, {image.height}, {round(font.getlength(char))}}},')
        # Cuatro niveles de cobertura para suavizar el texto con dos bits por píxel.
        values = [round(v / 85) for v in image.getdata()] + [0] * 3
        for i in range(0, image.width * image.height, 4):
            pixels.append(sum(values[i + j] << (2 * j) for j in range(4)))
    rows = ["  " + ", ".join(f"0x{v:02x}" for v in pixels[i:i+16]) + ","
            for i in range(0, len(pixels), 16)]
    header = (f"// Generado por tools/generar_fuente.py. Nunito ExtraBold {tamano} px, ver LICENSE-Nunito.txt.\n"
              "#pragma once\n" + previo + f"\nconstexpr GlifoBito GLIFOS_{sufijo}[] = {{\n")
    header += "\n".join(glyphs) + f"\n}};\n\nconstexpr uint8_t PIXELES_{sufijo}[] = {{\n"
    header += "\n".join(rows) + "\n};\n"
    (ROOT / archivo).write_text(header, encoding="utf8")
    print(f"{archivo}: {len(glyphs)} glifos, {len(pixels)} bytes de mapa de bits")


generar(20, "BITO", "bito_fuente.h", "#include <stdint.h>\n\n" + TIPO)
# La letra del menú.
generar(33, "MENU", "bito_fuente_menu.h", '#include "bito_fuente.h"\n')
# Los números gigantes de «Preguntar».
generar(66, "NUMERO", "bito_fuente_numero.h", '#include "bito_fuente.h"\n', "0123456789")
(ROOT / "LICENSE-Nunito.txt").write_bytes(license_text)
