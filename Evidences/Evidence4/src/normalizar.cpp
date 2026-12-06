// Diego Contreras
// A00845716

// El archivo viene en UTF-8. Ahi las letras normales (A-Z, a-z, espacio...)
// ocupan 1 byte, pero una letra con acento ocupa 2 bytes o mas:
// "á" son los bytes C3 A1. Por eso no basta con tolower: hay que reconocer
// la letra completa y cambiarla por la que no lleva acento.

#include "normalizar.h"

#include <cctype>
#include <string>
#include <vector>

namespace {

// Un grupo de letras con acento (mayusculas y minusculas) y lo que las reemplaza.
struct GrupoAcentos {
    std::string conAcento;
    std::string sinAcento;
};

// Letras con acento de los idiomas de Europa occidental, central y del norte.
const std::vector<GrupoAcentos> ACENTOS = {
    {"áàâäãåāăąÁÀÂÄÃÅĀĂĄ", "a"},
    {"çćĉċčÇĆĈĊČ", "c"},
    {"ďđðĎĐÐ", "d"},
    {"éèêëēĕėęěÉÈÊËĒĔĖĘĚ", "e"},
    {"ĝğġģĜĞĠĢ", "g"},
    {"ĥħĤĦ", "h"},
    {"íìîïĩīĭįıÍÌÎÏĨĪĬĮİ", "i"},
    {"ĵĴ", "j"},
    {"ķĶ", "k"},
    {"ĺļľŀłĹĻĽĿŁ", "l"},
    {"ñńņňÑŃŅŇ", "n"},
    {"óòôöõøōŏőÓÒÔÖÕØŌŎŐ", "o"},
    {"ŕŗřŔŖŘ", "r"},
    {"śŝşšŚŜŞŠ", "s"},
    {"ţťŧŢŤŦ", "t"},
    {"úùûüũūŭůűųÚÙÛÜŨŪŬŮŰŲ", "u"},
    {"ŵŴ", "w"},
    {"ýÿŷÝŸŶ", "y"},
    {"źżžŹŻŽ", "z"},
    {"æÆ", "ae"},
    {"œŒ", "oe"},
    {"ß", "ss"},
    {"þÞ", "th"},
};

// Cuantos bytes ocupa la letra, segun su primer byte:
// 0xxxxxxx = 1, 110xxxxx = 2, 1110xxxx = 3, 11110xxx = 4.
// Un byte suelto que no es inicio de letra se toma como de 1 byte.
int bytesDeLetra(unsigned char primerByte) {
    if (primerByte >= 0xF0) return 4;
    if (primerByte >= 0xE0) return 3;
    if (primerByte >= 0xC0) return 2;
    return 1;
}

// Algunos programas escriben la "á" como dos letras: la "a" normal y despues
// un acento suelto (de U+0300 a U+036F, en bytes de CC 80 a CD AF).
// Ese acento suelto se tira para que quede igual que la "á" de una sola letra.
bool esAcentoSuelto(const std::string& letra) {
    if (letra.size() != 2) {
        return false;
    }
    unsigned char primero = (unsigned char)letra[0];
    unsigned char segundo = (unsigned char)letra[1];
    return primero == 0xCC || (primero == 0xCD && segundo <= 0xAF);
}

// Regresa la letra sin acento. Si no esta en la lista se deja igual.
std::string quitarAcento(const std::string& letra) {
    for (const GrupoAcentos& grupo : ACENTOS) {
        if (grupo.conAcento.find(letra) != std::string::npos) {
            return grupo.sinAcento;
        }
    }
    return letra;
}

} // namespace

std::string normalizar(const std::string& nombre) {
    std::string resultado;
    size_t i = 0;
    while (i < nombre.size()) {
        unsigned char c = (unsigned char)nombre[i];
        if (c < 128) {
            // Letra normal de 1 byte: solo se pasa a minuscula
            resultado += (char)std::tolower(c);
            i++;
        } else {
            // Letra de varios bytes: se toma completa y se le quita el acento
            int largo = bytesDeLetra(c);
            std::string letra = nombre.substr(i, largo);
            if (!esAcentoSuelto(letra)) {
                resultado += quitarAcento(letra);
            }
            i += largo;
        }
    }
    return resultado;
}
