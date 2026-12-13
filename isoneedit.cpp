#include <iostream>
#include <string>
#include <cmath>
bool isedit(const std::string& s1, const std::string& s2) {
	int len1 = s1.length();
	int len2 = s2.length();
	if (std::abs(len1 - len2) > 1) return false;
	const std::string& shorter = (len1 < len2) ? s1 : s2;
	const std::string& longer = (len1 < len2) ? s2 : s1;
	bool foundDiff = false;
	int i = 0, j = 0;
	while (i < shorter.length() && j < longer.length()) {
		if (shorter[i] != longer[i]) {
			if (foundDiff) return false;
			foundDiff = true;
			if (shorter.length() == longer.length()) {
				i++;
				j++;
			}
			else {
				j++;
			}
		}
		else {
			i++;
			j++;
		}
	}
	return true;

}
int main() {
	std::cout << "\"cat\", \"cats\" -> " << (isOneEditAway("cat", "cats") ? "Yes" : "No") << "\n";
	std::cout << "\"cat\", \"cut\" -> " << (isOneEditAway("cat", "cut") ? "Yes" : "No") << "\n";
	std::cout << "\"cat\", \"cast\" -> " << (isOneEditAway("cat", "cast") ? "Yes" : "No") << "\n";
	std::cout << "\"cat\", \"at\" -> " << (isOneEditAway("cat", "at") ? "Yes" : "No") << "\n";
	std::cout << "\"cat\", \"dog\" -> " << (isOneEditAway("cat", "dog") ? "Yes" : "No") << "\n";
	std::cout << "\"cat\", \"act\" -> " << (isOneEditAway("cat", "act") ? "Yes" : "No") << "\n";

}