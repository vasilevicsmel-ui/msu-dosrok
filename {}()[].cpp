#include <iostream>
#include <string>
#include <stack>
bool isBalanced(const std::string& s) {
	std::stack<char> st;
	for (char c : s) {
		if (c == '(' || c == '[' || c == '{') {
			st.push(c);
		}
		else if (c == ')' || c == ']' || c == '}') {
			if (st.empty()) return false;
			char top = st.top();
			st.pop();
			if ((c == ')' && top != '(') || (c == ']' && top != '[') || (c == '}' && top != '{')) return false;
		}
	}
	return st.empty();
}
int main() {
    std::string test_cases[] = {
        "([]{})",      // Правильная
        "([{}])",      // Правильная
        "()",          // Правильная
        "([]",         // Неправильная (не закрыта)
        "([)]",        // Неправильная (неправильный порядок)
        "({[}])",      // Неправильная
        "",            // Правильная (пустая)
        "((()))",      // Правильная
        "([)]",        // Неправильная
    };

    for (const auto& test : test_cases) {
        std::cout << "\"" << test << "\" -> ";
        if (isBalanced(test)) {
            std::cout << "Правильная\n";
        }
        else {
            std::cout << "Неправильная\n";
        }
    }

    return 0;
}