#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>

int32_t main() {
  std::string pattern = "roygbvroygbv";
  std::string program =
      "vgovogorroggbbgoobovbrgbvggrbvoggbvorbvbvovvovorogbrvrvrogggogoggvggrgrrbgogbborbbgbbrbrorgvgrvgbggrrbrrvvggovog"
      "vgrborbobrbogovroogvggrgrorbrovrogroggbvgggbgoorrrbrvogvbvvoooogrvvvbbvggoroggrvbogrrvorvbrbovbgvborogrgrbgbggrr"
      "rrvvrrbgorgborbvgrvrrogrggrrggrbbbbvovrorrrrvbvorgrvogbvgoorbvggggrogobvbgvgvoogrgvoggbbvogogbrgggvbvovvvbvrogor"
      "vbrbrrrrvovggrrvogoggrovvgggggbrbbbvbvgbogobbvrgvobvbgvbbvvgorvgrgogoobgvrvbvggorrrogrrbgbvgooggggoogogbgrrvoorr"
      "vgvbrgorgggbgvgovrrvrbgvgrrrvgogrvrgobggvbrgbgrvoggggovogorovvvorrgrorvorbvvrrgbbrgbrggbvggbbrorggboggvrobvbrgoo"
      "rgvgrrbrovgrgbrgrobbgvvgbbooogovogvgovrbrogvrrvoborggvrvrvvrrgvvggvgbvogggrvgoogvrgrvrroggbrgvgbgorbgorrgbbvgbbb"
      "govrvvgorrbvgvbvovvoovvgvgggbooovrvrrrgogbbogbgogrbrbbgrvbbrbvbgvrbgobgrobgggggorgggrrgoggrgrgvrrbgbobggbvrbrbgg"
      "rogrborvvvbrbbrogrrggrovgrgvovgvorrrogobgogrvogvrgrgvovrgvgrrrrgobgvrvrbbgrgoorgrgbggrrobbgborbogbbvrvobgbbggbgg"
      "ogorrgoovoggobgggvvovbrogggvbgogobobgvbgbgogrvvbrgvrgrgbovbogrobogbogoogorbrgbrrbrrgroogggrbbggrbbggvborgroogrvr"
      "gvovvvooobbggrogvobogvgobooogoooggrogooggvvborogrgbbooorgvgovb";

  size_t stepsA = 0;
  size_t pos = 0;
  for (char c : program) {
    auto next = pattern.find(c, pos + 1);
    stepsA += next - pos;
    pos = next % (pattern.length() / 2);
  }

  size_t rCount = std::count(program.begin(), program.end(), 'r');
  size_t oCount = std::count(program.begin(), program.end(), 'o');
  size_t yCount = std::count(program.begin(), program.end(), 'y');
  size_t gCount = std::count(program.begin(), program.end(), 'g');
  size_t bCount = std::count(program.begin(), program.end(), 'b');
  size_t vCount = std::count(program.begin(), program.end(), 'v');
  size_t stepsB = 6 * (rCount + oCount + yCount + gCount + bCount + vCount) - 5;

  std::cout << "Part A: " << stepsA << std::endl;
  std::cout << "Part B: " << stepsB << std::endl;
}