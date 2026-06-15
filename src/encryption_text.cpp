#include "encryption_text.h"
#include <fstream>
#include <iostream>
#include <windows.h>

EncryptionText::EncryptionText(int shift, std::string key) : _shift(shift), _key(key)
{}

void EncryptionText::readFile(std::stringstream& ss, const std::string& filePath)
{
    ss.str("");
    ss.clear();

    std::ifstream in(filePath, std::ios::binary);

    if (!in.is_open()) return;

    ss << in.rdbuf();
    in.close();
}

void EncryptionText::writeFile(const std::string& filePath, const std::string& text)
{
    std::ofstream out(filePath, std::ios::binary);

    if (out.is_open()) {
        out << text;
        out.close();
    }
}

std::string EncryptionText::caesarCipher(std::string& text, int shift)
{
    for (size_t i = 0; i < text.length(); ++i) {
        unsigned char c = text[i];
        text[i] = (c + shift + 256) % 256;
    }
    return text;
}

std::string EncryptionText::vigenereCipher(const std::string& text, std::string& key, bool encryption)
{
    std::string result = "";
    size_t keyIndex = 0;

    for (int i = 0; i < text.length(); ++i)
    {
        size_t textPos = _alphabet.find(text[i]);
        size_t keyPos = _alphabet.find(key[keyIndex % key.length()]);

        if (textPos == -1 || keyPos == -1)
        {
            result += text[i];
        }
        else
        {
            int index = 0;

            if (encryption)
            {
                index = (textPos + keyPos) % length;
            }
            else
            {
                index = (textPos - keyPos + length) % length;
            }

            result += _alphabet[index];
        }
    }

    return result;
}

void EncryptionText::textEncryptByCaesar()
{
    std::string text = _text.str();
    std::string encryptedText = caesarCipher(text, _shift);

    writeFile("encryptedCaesar.txt", encryptedText);
}

void EncryptionText::textDecryptByCaesar()
{
    std::stringstream ss;
    readFile(ss, "encryptedCaesar.txt");

    std::string text = ss.str();
    std::string decryptedText = caesarCipher(text, -_shift);

    writeFile("decryptedCaesar.txt", decryptedText);
}

void EncryptionText::textEncryptByVigenere()
{
    std::string encryptedText = vigenereCipher(_text.str(), _key, true);
    writeFile("encryptedVigenere.txt", encryptedText);
}

void EncryptionText::textDecryptByVigenere()
{
    std::stringstream ss;
    readFile(ss, "encryptedVigenere.txt");

    std::string decryptedText = vigenereCipher(ss.str(), _key, false);
    writeFile("decryptedVigenere.txt", decryptedText);
}

void EncryptionText::compareTextAndDecrypted()
{
    std::stringstream ssCaesar, ssVigenere;

    readFile(ssCaesar, "decryptedCaesar.txt");
    readFile(ssVigenere, "decryptedVigenere.txt");

    std::cout << "Caesar match: " << (_text.str() == ssCaesar.str() ? "YES" : "NO") << "\n";
    std::cout << "Vigenere match: " << (_text.str() == ssVigenere.str() ? "YES" : "NO") << "\n";
}

void EncryptionText::start()
{
    readFile(_text, "text.txt");

    textEncryptByCaesar();
    textDecryptByCaesar();

    textEncryptByVigenere();
    textDecryptByVigenere();

    compareTextAndDecrypted();
}