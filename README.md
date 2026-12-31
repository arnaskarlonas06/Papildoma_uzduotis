# Papildoma C++ užduotis – JAV straipsnio analizė

Ši programa perskaito tekstą apie **Jungtines Amerikos Valstijas (JAV)** ir atlieka tris dalykus: suskaičiuoja pasikartojančius žodžius, surašo jų eilučių numerius ir išrenka internetinius adresus.

Teksto tema pasirinkta pagal lietuviškos Vikipedijos straipsnį: [Jungtinės Amerikos Valstijos](https://lt.wikipedia.org/wiki/Jungtin%C4%97s_Amerikos_Valstijos). Failas `straipsnis_jav.txt` yra **savarankiškai parašyta JAV apžvalga**, o ne pažodžiui perkopijuotas Vikipedijos turinys. Tekste tyčia paliktos įvairių formų URL nuorodos, kad būtų ką tikrinti.

![Programos veikimo schema](iliustracijos/veikimo_schema.svg)

## Kas įgyvendinta?

| Reikalavimas | Realizacija |
|---|---|
| Bent 1000 žodžių tekstas | JAV apžvalga: 1692 žodžiai, neskaičiuojant URL |
| Žodžių pasikartojimų skaičius | `std::map` saugo kiekvieną žodį ir jo kiekį; į failą rašomi tik pasikartoję daugiau nei vieną kartą |
| Cross-reference lentelė | `std::set` išsaugo eilučių numerius, todėl tas pats numeris nesidubliuoja |
| Pilni ir trumpi URL | Ieškoma naudojant `std::regex`; randami `https://`, `http://`, `www.` ir adresai be šių dalių |
| Lietuviškos raidės | UTF-8 simboliai skaitomi kaip simboliai, o ne atskiri baitai; didžiosios lietuviškos raidės pakeičiamos mažosiomis |
| Kompiliavimas | CMake, C++17; pridėtas ir Code::Blocks projekto failas |
| Tvarkinga repozitorija | `.gitignore` neįtraukia sukompiliuotų programų, laikinų failų ir darbinio `build` katalogo |

## Kaip atrodo projekto failai?

```text
JAV_papildoma_uzduotis/
├── pagrindinis.cpp
├── straipsnis_jav.txt
├── CMakeLists.txt
├── JAVAnalize.cbp
├── README.md
├── .gitignore
├── iliustracijos/
│   └── veikimo_schema.svg
└── pavyzdiniai_rezultatai/
    ├── zodziu_statistika.txt
    ├── eiluciu_indeksas.txt
    └── url_adresai.txt
```

Atskirų `.h` failų nereikia: užduočiai užtenka vieno aiškiai į funkcijas suskirstyto C++ failo. Standartinės bibliotekos (`<map>`, `<set>`, `<string>`, `<regex>`) įtraukiamos tiesiogiai.

## Kompiliavimas ir paleidimas (Windows CMD)

Pavyzdys, kai projektas išarchyvuotas į OneDrive Desktop:

```cmd
cd /d "%USERPROFILE%\OneDrive\Desktop\JAV_papildoma_uzduotis"
set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build\JAVAnalize.exe
```

Po paleidimo galima atidaryti sugeneruotus failus:

```cmd
notepad zodziu_statistika.txt
notepad eiluciu_indeksas.txt
notepad url_adresai.txt
```

**Code::Blocks:** atidarykite `JAVAnalize.cbp`, pasirinkite `Debug` arba `Release` ir spauskite **Build and Run (F9)**. Svarbu, kad programos darbinis katalogas būtų projekto šaknis, kur yra `straipsnis_jav.txt`.

**Be CMake:**

```cmd
g++ -std=c++17 -Wall -Wextra pagrindinis.cpp -o JAVAnalize.exe
JAVAnalize.exe
```

**Kitas tekstas:** galima nurodyti ir kitą failą, pavyzdžiui:

```cmd
build\JAVAnalize.exe mano_tekstas.txt
```

Jį taip pat reikia išsaugoti UTF-8 koduote.

## Ką išsaugo programa?

| Failas | Turinys |
|---|---|
| `zodziu_statistika.txt` | Tik daugiau nei vieną kartą pasikartoję žodžiai su kiekiu, surikiuoti nuo dažniausių |
| `eiluciu_indeksas.txt` | Kiekvienas pasikartojantis žodis, jo kiekis ir visų eilučių numeriai |
| `url_adresai.txt` | Aptikti URL, jų pasikartojimų kiekis ir eilučių numeriai |

Pavyzdžiui, žodis `jav` atpažįstamas vienodai, nesvarbu, ar tekste parašyta `JAV`, ar `jav`. Jei žodis vienoje eilutėje paminėtas tris kartus, bendras jo kiekis padidėja trimis, bet eilučių sąraše tos eilutės numeris lieka vienas.

## Patikrinti rezultatai

2026-12-31 projektas sukompiliuotas su GCC 14.2 ir CMake, tada paleistas su `straipsnis_jav.txt`.

| Rodiklis | Rezultatas |
|---|---:|
| Teksto eilučių | 55 |
| Žodžių (be URL) | 1692 |
| Skirtingų žodžių | 1090 |
| Daugiau kaip kartą pasikartojančių žodžių | 239 |
| Skirtingų aptiktų URL | 20 |

Aptikti, pavyzdžiui, tokie adresai:

```text
https://lt.wikipedia.org/wiki/Jungtin%C4%97s_Amerikos_Valstijos
https://www.nps.gov/
http://www.noaa.gov
www.nasa.gov
nasa.gov
vu.lt
saitas.xyz
```

Visi trys tikrojo paleidimo rezultatų failai pridėti kataloge `pavyzdiniai_rezultatai/`. Bandymu taip pat patikrintos lietuviškos didžiosios raidės, URL skyrybos ženklai ir ilgos galūnės (`.museum`, `xn--...`).

## Kodėl pasirinkau šiuos konteinerius?

`std::string` reikalingas teksto eilutėms ir žodžiams laikyti. `std::map` naudoju todėl, kad kiekvienam skirtingam žodžiui galiu priskirti jo pasikartojimų skaičių. Taip pat su žodžiu saugau `std::set` eilučių numerių. Šis rinkinys patogus tuo, kad neleidžia to paties numerio įrašyti kelis kartus. Dar vienas `std::map` naudojamas rastiems URL adresams.

`std::regex` ieško internetinių adresų, o prieš skaičiuojant žodžius aptiktos nuorodų vietos pakeičiamos tarpais. Taip, pavyzdžiui, žodis `nasa` iš `www.nasa.gov` nepatenka į įprastų žodžių statistiką. Skyrybos ženklai nepriskiriami žodžiams.

URL atpažinimas paremtas adreso forma ir nėra pririštas vien prie `.lt` ar `.com`. Tai leidžia aptikti ir `.xyz`, `.museum`, `.gov` bei punycode galūnes. Vis dėlto programa **netikrina domenų pagal oficialų IANA galūnių registrą** ir netikrina, ar svetainė iš tiesų egzistuoja. Tarptautiniai domenų vardai, užrašyti ne ASCII, o tiesioginėmis kitų abėcėlių raidėmis, gali būti atpažįstami ne visi. Oficialus galūnių sąrašas: https://data.iana.org/TLD/tlds-alpha-by-domain.txt.

## Ką parodyti atsiskaitymo metu?

1. Atidaryti `straipsnis_jav.txt` ir parodyti, kad tekstas apie JAV ilgesnis kaip 1000 žodžių, jame yra skirtingų URL pavyzdžių.
2. Atidaryti `pagrindinis.cpp`, parodyti `suskaiciuotiZodzius`, `surastiNuorodas` ir `std::map` / `std::set` naudojimą.
3. Paleisti programą ir parodyti tris sugeneruotus rezultatų failus.
4. Parodyti `CMakeLists.txt` ir `.gitignore`, o prieš įkeliant į GitHub pridėti savo kompiuteryje padarytą tikro paleidimo ekrano nuotrauką.

Svarbu: projekto failai dar **neįkelti į GitHub**. Prieš galutinį pateikimą reikia sukurti repozitoriją, ją užpildyti, patikrinti README ir, jei dėstytojas reikalauja, paskelbti Release.
