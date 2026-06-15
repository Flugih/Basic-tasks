#ifndef ENCRYPTIONTEXT_H
#define ENCRYPTIONTEXT_H

#include <string>
#include <sstream>

class EncryptionText
{
private:
	std::stringstream _text;
	std::string _key;
	int _shift;

	std::string _alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,!?;:()\"'—–-";
	int length = _alphabet.length();

	void readFile(std::stringstream& ss, const std::string& filePath);
	void writeFile(const std::string& filePath, const std::string& text);

	std::string caesarCipher(std::string& text, int shift);
	std::string vigenereCipher(const std::string& text, std::string& key, bool encryption);

	void textEncryptByCaesar();
	void textDecryptByCaesar();

	void textEncryptByVigenere();
	void textDecryptByVigenere();

	void compareTextAndDecrypted();
public:
	EncryptionText(int shift = 1, std::string key = "");

	void start();
};

#endif // !ENCRYPTIONTEXT_H