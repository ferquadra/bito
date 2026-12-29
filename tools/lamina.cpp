// Boceto de proporciones, no una captura del LCD. Una semilla fija por paleta.
// c++ -std=c++11 tools/lamina.cpp -o build/lamina && build/lamina > identidad.svg
#include <cstdio>
#include <initializer_list>
#include "../bito_identidad.h"

int main() {
  puts(R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="900" height="900" viewBox="-30 0 900 900">
<rect x="-30" width="900" height="900" rx="24" fill="#102936"/>
<g font-family="Helvetica, sans-serif" fill="#bdf1d7" text-anchor="middle" font-size="17">
<text x="150" y="38">Huevo</text><text x="340" y="38">Niñez</text>
<text x="530" y="38">Juventud</text><text x="720" y="38">Vejez</text>)svg");
  for (int color = 0; color < 6; ++color) {
    unsigned id = 1;
    while (Vida::generarV1(id).color != color) ++id;
    const auto r = Vida::generarV1(id);
    const auto p = Vida::paletas[color];
    const int y = 180 + color * 139;
    printf("<text x=\"36\" y=\"%d\" font-size=\"14\">#%u</text>\n", y - 44, id);
    for (int etapa = 0; etapa < 4; ++etapa) {
      printf("<g transform=\"translate(%d %d) scale(%.2f) translate(-120 -212)\">\n",
             150 + etapa * 190, y, etapa == 1 ? .47 : .63);
      puts("<ellipse cx=\"120\" cy=\"211\" rx=\"68\" ry=\"8\" fill=\"#06141d\"/>");
      if (!etapa) {
        printf("<path d=\"M120 79 C72 79 28 211 120 211 S168 79 120 79\" fill=\"#%06x\" stroke=\"#%06x\" stroke-width=\"4\"/>", p.panza, p.borde);
        printf("<g fill=\"#%06x\"><circle cx=\"100\" cy=\"145\" r=\"12\"/><circle cx=\"134\" cy=\"177\" r=\"15\"/><circle cx=\"141\" cy=\"121\" r=\"7\"/></g></g>\n", p.piel);
        continue;
      }
      printf("<path fill=\"%s\" d=\"M120 73 Q82 58 %d 25 Q125 29 120 73 Q123 36 155 %d Q152 67 120 73\"/>",
             etapa == 3 ? "#ffcf59" : "#b5e966", 93 + r.hoja, 40 - r.hoja);
      printf("<g fill=\"#%06x\" stroke=\"#%06x\" stroke-width=\"4\">", p.piel, p.borde);
      puts(R"svg(<ellipse cx="86" cy="202" rx="19" ry="10"/><ellipse cx="154" cy="202" rx="19" ry="10"/>
<ellipse cx="52" cy="163" rx="12" ry="19"/><ellipse cx="188" cy="163" rx="12" ry="19"/>
<path d="M120 61 C33 61 8 205 120 205 S207 61 120 61"/></g>)svg");
      printf("<ellipse cx=\"120\" cy=\"178\" rx=\"40\" ry=\"21\" fill=\"#%06x\"/>", p.panza);
      for (int lado : {-1, 1}) {
        const int x = 120 + lado * 33;
        printf("<ellipse cx=\"%d\" cy=\"140\" rx=\"11\" ry=\"6\" fill=\"#%06x\"/>", 120 + lado * 47, p.mejilla);
        printf("<ellipse cx=\"%d\" cy=\"119\" rx=\"%.1f\" ry=\"%d\" fill=\"#163444\"/><circle cx=\"%d\" cy=\"113\" r=\"4\" fill=\"white\"/>",
               x, 11.5 + r.ojo + (etapa == 1 ? 2 : 0), etapa == 1 ? 19 : 16, x - 3);
      }
      puts("<path d=\"M104 149 Q120 165 136 149\" fill=\"none\" stroke=\"#163444\" stroke-width=\"5\" stroke-linecap=\"round\"/></g>");
    }
  }
  puts("</g></svg>");
}
