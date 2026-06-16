#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <bitset>
#include <cctype>
#include <sstream>

// Zeigt das Hauptmenü mit allen verfügbaren Funktionen an. void zeigeMenue()
void zeigeMenue()
{
    std::cout << "\nHEX/BIN/CHAR Datei-Editor\n";
    std::cout << "-------------------------\n";
    std::cout << "1 - Datei laden\n";
    std::cout << "2 - Datei anzeigen\n";
    std::cout << "3 - Byte bearbeiten\n";
    std::cout << "4 - Datei speichern\n";
    std::cout << "5 - Beenden\n";
    std::cout << "\nAuswahl: ";
}
// Öffnet eine Datei im Binärmodus und speichert deren Inhalt byteweise im Datenvektor.
bool ladeDatei(std::vector<unsigned char>& daten, std::string& dateipfad)
{
    std::cout << "Bitte Dateipfad eingeben: ";
    std::getline(std::cin, dateipfad);

    std::ifstream datei(dateipfad, std::ios::binary);

    if (!datei)
    {
        std::cout << "Fehler: Datei konnte nicht geoeffnet werden.\n";
        return false;
    }

    daten.clear();

    char zeichen;
    while (datei.get(zeichen))
    {
        daten.push_back(static_cast<unsigned char>(zeichen));
    }

    std::cout << "Datei wurde erfolgreich geladen.\n";
    std::cout << "Anzahl geladener Bytes: " << daten.size() << "\n";

    return true;
}
// Gibt die geladenen Bytes als Adresse, HEX, BIN und Zeichen aus.

void zeigeDatei(const std::vector<unsigned char>& daten)

// Prüfen, ob bereits eine Datei geladen wurde.
{
    if (daten.empty()) 
    {
        std::cout << "Es wurde noch keine Datei geladen.\n";
    }
    else
    {
        std::cout << "\nAdresse | HEX | BIN      | CHAR\n";
        std::cout << "--------|-----|----------|------\n";

        // Alle gespeicherten Bytes nacheinander durchlaufen.
        for (std::size_t i = 0; i < daten.size(); i++)
        {
            unsigned char byte = daten[i];

            std::cout << std::setw(7) << i << " | ";

            std::cout << std::uppercase
                << std::hex
                << std::setw(2)
                << std::setfill('0')
                << static_cast<int>(byte)
                << std::dec
                << std::setfill(' ')
                << "  | ";

            std::cout << std::bitset<8>(byte) << " | ";

            // Nicht druckbare Zeichen werden durch einen Punkt dargestellt.
            if (std::isprint(byte))
            {
                std::cout << byte;
            }
            else
            {
                std::cout << ".";
            }

            std::cout << "\n";
        }
    }
}
// Ermöglicht die Änderung eines Bytes anhand seiner Adresse.
void bearbeiteByte(std::vector<unsigned char>& daten)
{
    if (daten.empty())
    {
        std::cout << "Es wurde noch keine Datei geladen.\n";
        return;
    }

    std::size_t adresse;
    std::string hexEingabe;
    int neuerWert;

    std::cout << "Welche Adresse soll bearbeitet werden? ";
    std::cin >> adresse;

    // Prüfen, ob die eingegebene Adresse existiert.
    if (adresse >= daten.size())
    {
        std::cout << "Fehler: Diese Adresse existiert nicht.\n";
        return;
    }

    std::cout << "Neuen HEX-Wert eingeben (00 bis FF): ";
    std::cin >> hexEingabe;

    // Den eingegebenen HEX-Wert in eine Ganzzahl umwandeln.
    std::stringstream ss(hexEingabe);
    ss >> std::hex >> neuerWert;

    // Prüfen, ob der Wert ein gültiges Byte von 0 bis 255 ist.
    if (ss.fail() || neuerWert < 0 || neuerWert > 255)
    {
        std::cout << "Fehler: Ungueltiger HEX-Wert.\n";
        return;
    }

    // Den bisherigen Bytewert an der ausgewählten Adresse ersetzen.
    daten[adresse] = static_cast<unsigned char>(neuerWert);
    std::cout << "Byte wurde erfolgreich geaendert.\n";
}

// Schreibt die veränderten Bytes im Binärmodus zurück in die Datei.
bool speichereDatei(const std::vector<unsigned char>& daten, const std::string& dateipfad)
{
    if (daten.empty())
    {
        std::cout << "Es wurde noch keine Datei geladen.\n";
        return false;
    }

    if (dateipfad.empty())
    {
        std::cout << "Fehler: Es ist kein Dateipfad bekannt.\n";
        return false;
    }

    // Datei im Binärmodus zum Schreiben öffnen.
    std::ofstream datei(dateipfad, std::ios::binary);

    if (!datei)
    {
        std::cout << "Fehler: Datei konnte nicht zum Speichern geoeffnet werden.\n";
        return false;
    }

    // Alle Bytes nacheinander in die Datei schreiben.
    for (std::size_t i = 0; i < daten.size(); i++)
    {
        datei.put(static_cast<char>(daten[i]));
    }

    std::cout << "Datei wurde erfolgreich gespeichert.\n";
    return true;
}
int main()
{
    int auswahl = 0;// Speichert die aktuelle Menüauswahl.
    std::vector<unsigned char> daten; // Enthält die byteweise eingelesenen Dateidaten.
    std::string dateipfad; // Speichert den Pfad der aktuell geladenen Datei.

    // Hauptschleife: Wiederholen, bis der Benutzer Option 5 auswählt.
    while (auswahl != 5)
    {
      zeigeMenue();

        std::cin >> auswahl;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // Die zur Auswahl passende Programmfunktion aufrufen.
        if (auswahl == 1)
        {
            ladeDatei(daten, dateipfad);
        }
        else if (auswahl == 2)
        {
            zeigeDatei(daten);
        }
        else if (auswahl == 3)
        {
            bearbeiteByte(daten);
        }
        else if (auswahl == 4)
        {
            speichereDatei(daten, dateipfad);
        }
        else if (auswahl == 5)
        {
            std::cout << "Programm wird beendet.\n";
        }
        else
        {
            std::cout << "Ungueltige Auswahl.\n";
        }
    }

    return 0;
}