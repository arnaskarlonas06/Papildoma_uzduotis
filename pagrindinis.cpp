#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

struct ZodzioDuomenys {
    int kiekis = 0;
    std::set<int> eilutes;
};

struct NuorodosDuomenys {
    int kiekis = 0;
    std::set<int> eilutes;
};

char32_t paimtiSimboli(const std::string& tekstas, std::size_t& vieta) {
    const unsigned char pirmas = static_cast<unsigned char>(tekstas[vieta++]);
    if (pirmas < 128) return pirmas;
    int liko = 0;
    char32_t simbolis = 0;
    if ((pirmas & 0xE0) == 0xC0) {
        liko = 1;
        simbolis = pirmas & 0x1F;
    } else if ((pirmas & 0xF0) == 0xE0) {
        liko = 2;
        simbolis = pirmas & 0x0F;
    } else if ((pirmas & 0xF8) == 0xF0) {
        liko = 3;
        simbolis = pirmas & 0x07;
    } else {
        return U' ';
    }

    if (vieta + liko > tekstas.size()) {
        vieta = tekstas.size();
        return U' ';
    }
    for (int i = 0; i < liko; ++i) {
        const unsigned char dalis = static_cast<unsigned char>(tekstas[vieta]);
        if ((dalis & 0xC0) != 0x80) return U' ';
        simbolis = (simbolis << 6) | (dalis & 0x3F);
        ++vieta;
    }
    return simbolis;
}

std::string irasytiSimboli(char32_t simbolis) {
    std::string dalis;
    if (simbolis < 0x80) {
        dalis += static_cast<char>(simbolis);
    } else if (simbolis < 0x800) {
        dalis += static_cast<char>(0xC0 | (simbolis >> 6));
        dalis += static_cast<char>(0x80 | (simbolis & 0x3F));
    } else if (simbolis < 0x10000) {
        dalis += static_cast<char>(0xE0 | (simbolis >> 12));
        dalis += static_cast<char>(0x80 | ((simbolis >> 6) & 0x3F));
        dalis += static_cast<char>(0x80 | (simbolis & 0x3F));
    } else {
        dalis += static_cast<char>(0xF0 | (simbolis >> 18));
        dalis += static_cast<char>(0x80 | ((simbolis >> 12) & 0x3F));
        dalis += static_cast<char>(0x80 | ((simbolis >> 6) & 0x3F));
        dalis += static_cast<char>(0x80 | (simbolis & 0x3F));
    }
    return dalis;
}

bool yraRaide(char32_t simbolis) {
    if (simbolis >= U'a' && simbolis <= U'z') return true;
    if (simbolis >= U'A' && simbolis <= U'Z') return true;
    if (simbolis >= 0x00C0 && simbolis <= 0x024F &&
        simbolis != 0x00D7 && simbolis != 0x00F7) return true;
    return false;
}

char32_t mazojiRaide(char32_t simbolis) {
    if (simbolis >= U'A' && simbolis <= U'Z') return simbolis + 32;
    if ((simbolis >= 0x00C0 && simbolis <= 0x00D6) ||
        (simbolis >= 0x00D8 && simbolis <= 0x00DE)) return simbolis + 32;

    switch (simbolis) {
        case U'Ą': return U'ą';
        case U'Č': return U'č';
        case U'Ę': return U'ę';
        case U'Ė': return U'ė';
        case U'Į': return U'į';
        case U'Š': return U'š';
        case U'Ų': return U'ų';
        case U'Ū': return U'ū';
        case U'Ž': return U'ž';
        default: return simbolis;
    }
}

void uzskaitytiZodi(const std::string& zodis, int eilute,
                   std::map<std::string, ZodzioDuomenys>& zodynas) {
    if (zodis.empty()) return;
    ++zodynas[zodis].kiekis;
    zodynas[zodis].eilutes.insert(eilute);
}

void suskaiciuotiZodzius(const std::string& eilutesTekstas, int eilutesNumeris, std::map<std::string, ZodzioDuomenys>& zodynas) {
    std::string renkamasZodis;
    for (std::size_t vieta = 0; vieta < eilutesTekstas.size();) {
        const char32_t simbolis = paimtiSimboli(eilutesTekstas, vieta);
        if (yraRaide(simbolis)) {
            renkamasZodis += irasytiSimboli(mazojiRaide(simbolis));
        } else {
            uzskaitytiZodi(renkamasZodis, eilutesNumeris, zodynas);
            renkamasZodis.clear();
        }
    }
    uzskaitytiZodi(renkamasZodis, eilutesNumeris, zodynas);
}

void surastiNuorodas(std::string& eilute, int eilutesNumeris, std::map<std::string, NuorodosDuomenys>& nuorodos) {
    static const std::regex adresas(
        R"adresas((?:https?://)?(?:[a-z0-9](?:[a-z0-9-]*[a-z0-9])?\.)+(?:xn--[a-z0-9-]{2,59}|[a-z]{2,63})(?::[0-9]{1,5})?(?:[/?#][^\s<>"']*)?)adresas",
        std::regex::icase
    );

    const std::string pradineEilute = eilute;
    for (std::sregex_iterator r(pradineEilute.begin(), pradineEilute.end(), adresas), galas;
         r != galas; ++r) {
        const std::size_t nuo = static_cast<std::size_t>(r->position());

        if (nuo > 0) {
            const unsigned char pries = static_cast<unsigned char>(pradineEilute[nuo - 1]);
            if ((pries >= 'a' && pries <= 'z') || (pries >= 'A' && pries <= 'Z') ||
                (pries >= '0' && pries <= '9') || pries == '_' || pries == '-' || pries >= 128)
                continue;
        }

        std::string rastas = r->str();
        while (!rastas.empty() &&
               std::string(".,;:!?)]}").find(rastas.back()) != std::string::npos) {
            rastas.pop_back();
        }
        if (rastas.empty()) continue;

        ++nuorodos[rastas].kiekis;
        nuorodos[rastas].eilutes.insert(eilutesNumeris);

        std::fill(eilute.begin() + nuo, eilute.begin() + nuo + rastas.size(), ' ');
    }
}

void surasytiEilutes(std::ostream& failas, const std::set<int>& eilutes) {
    bool pirma = true;
    for (int numeris : eilutes) {
        if (!pirma) failas << ", ";
        failas << numeris;
        pirma = false;
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const std::string tekstoFailas = (argc > 1) ? argv[1] : "straipsnis_jav.txt";
    std::ifstream tekstas(tekstoFailas);
    if (!tekstas) {
        std::cerr << "Nepavyko atidaryti " << tekstoFailas << "\n";
        return 1;
    }

    std::map<std::string, ZodzioDuomenys> zodynas;
    std::map<std::string, NuorodosDuomenys> nuorodos;
    std::string eilute;
    int eilutesNumeris = 0;

    while (std::getline(tekstas, eilute)) {
        ++eilutesNumeris;
        surastiNuorodas(eilute, eilutesNumeris, nuorodos);
        suskaiciuotiZodzius(eilute, eilutesNumeris, zodynas);
    }

    std::vector<std::pair<std::string, ZodzioDuomenys>> pasikartojantys;
    int visuZodziu = 0;
    for (const auto& irasas : zodynas) {
        visuZodziu += irasas.second.kiekis;
        if (irasas.second.kiekis > 1) pasikartojantys.push_back(irasas);
    }
    std::sort(pasikartojantys.begin(), pasikartojantys.end(),
              [](const auto& kairys, const auto& desinys) {
                  if (kairys.second.kiekis != desinys.second.kiekis)
                      return kairys.second.kiekis > desinys.second.kiekis;
                  return kairys.first < desinys.first;
              });
    std::ofstream zodziuFailas("zodziu_statistika.txt");
    std::ofstream eiluciuFailas("eiluciu_indeksas.txt");
    std::ofstream nuoroduFailas("url_adresai.txt");
    if (!zodziuFailas || !eiluciuFailas || !nuoroduFailas) {
        std::cerr << "Nepavyko sukurti rezultatų failų.\n";
        return 1;
    }
    zodziuFailas << "ŽODŽIŲ PASIKARTOJIMAI (tik daugiau kaip 1 kartą)\n\n";
    eiluciuFailas << "ŽODŽIŲ VIETOS TEKSTE (tik daugiau kaip 1 kartą)\n\n";
    for (const auto& irasas : pasikartojantys) {
        zodziuFailas << irasas.first << " – " << irasas.second.kiekis << " kart.\n";
        eiluciuFailas << irasas.first << " (" << irasas.second.kiekis << " kart.) - eilutės: ";
        surasytiEilutes(eiluciuFailas, irasas.second.eilutes);
        eiluciuFailas << '\n';
    }
    nuoroduFailas << "TEKSTE RASTI INTERNETINIAI ADRESAI\n\n";
    for (const auto& irasas : nuorodos) {
        nuoroduFailas << irasas.first << " (" << irasas.second.kiekis << " kart.) - eilutės: ";
        surasytiEilutes(nuoroduFailas, irasas.second.eilutes);
        nuoroduFailas << '\n';
    }

    std::cout << "JAV straipsnio analizė\n" << "Eilučių: " << eilutesNumeris << '\n'
              << "Žodžių (be URL): " << visuZodziu << '\n' << "Skirtingų žodžių: " << zodynas.size() << '\n'
              << "Pasikartojančių žodžių: " << pasikartojantys.size() << '\n' << "Skirtingų URL: " << nuorodos.size() << "\n\n";
    std::cout << "URL adresai:\n";
    for (const auto& irasas : nuorodos)
        std::cout << "  " << irasas.first << '\n';

    std::cout << "\nRezultatai išsaugoti: zodziu_statistika.txt, "
                 "eiluciu_indeksas.txt, url_adresai.txt\n";
    if (visuZodziu < 1000)
        std::cout << "Pastaba: tekste mažiau kaip 1000 žodžių.\n";

    return 0;
}
