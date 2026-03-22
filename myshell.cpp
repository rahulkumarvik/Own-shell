#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <cstdlib>

using namespace std;

// Function to split string into tokens
vector<string> tokenize(const string& input) {
    vector<string> tokens;
    istringstream iss(input);
    string token;
    while (iss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    string input;
    
    while (true) {
        cout << "@rahulshell> ";
        if (!getline(cin, input)) {
            cout << endl;
            break; // Handle EOF (Ctrl+D)
        }
        
        vector<string> tokens = tokenize(input);
        
        if (tokens.empty()) {
            continue;
        }
        
        // Built-in command: exit
        if (tokens[0] == "exit") {
            break;
        }
        
        // Built-in command: cd
        if (tokens[0] == "cd") {
            if (tokens.size() < 2) {
                cerr << "myshell: expected argument to \"cd\"\n";
            } else {
                if (chdir(tokens[1].c_str()) != 0) {
                    perror("myshell");
                }
            }
            continue;
        }
        
        // External commands
        vector<char*> args;
        for (const auto& token : tokens) {
            args.push_back(const_cast<char*>(token.c_str()));
        }
        args.push_back(nullptr); // execvp expects a null-terminated array
        
        pid_t pid = fork();
        
        if (pid < 0) {
            // Fork failed
            perror("myshell");
        } else if (pid == 0) {
            // Child process
            if (execvp(args[0], args.data()) == -1) {
                perror("myshell");
            }
            exit(EXIT_FAILURE);
        } else {
            // Parent process
            int status;
            do {
                waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        }
    }
    
    return 0;
}
