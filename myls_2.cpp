#include <iostream>
#include <string>
#include <iomanip>
//#include <stdlib.h> // For free()
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <cstring>
#include <ctime>

using namespace std;

// function to sort an array of string of some size.
void sort(string n[], int size) {
	for (int i = 0; i < size-1; i++) {
		for (int j = 0; j < size; j++) {
			if (n[j] > n[j]) {
				string temp = n[i];
				n[i] = n[j];
				n[j] = temp;
			}
		}
	}
}

// functino to get permission from mode
// step 3
string formatPermissions(mode_t mode) {
	string perms(10, '-');

	if (mode & S_IRUSR) perms[0] = 'r';
    if (mode & S_IWUSR) perms[1] = 'w';
    if (mode & S_IXUSR) perms[2] = 'x';

    if (mode & S_IRGRP) perms[3] = 'r';
    if (mode & S_IWGRP) perms[4] = 'w';
    if (mode & S_IXGRP) perms[5] = 'x';

    if (mode & S_IROTH) perms[6] = 'r';
    if (mode & S_IWOTH) perms[7] = 'w';
    if (mode & S_IXOTH) perms[8] = 'x';

	if (mode & S_IXOTH) perms[9] = 'x';

	return perms;
}

// finction to return "[DIR]     ", ["SYMLNK]", "[FILE]    ", "[OTHER]  "
// based on the mode
// step 3
string fileType(mode_t mode) {
	if (S_ISDIR(mode)) return "[DIR]     ";
	if (S_ISLNK(mode)) return "[SYMLNK]  ";
	if (S_ISREG(mode)) return "[FILE]    ";
	
	return "[OTHER]   ";
}

// function to format time as [Month name] [day] [hour]:[min]
// step 3
string formatTime(time_t t) {
	char buffer[80];
	struct tm * timeinfo = localtime(&t);

	strftime(buffer, 80, "%b %d %H:%M", timeinfo);

	return string(buffer);
}

int main() {
	char cwd[256];
	string names[256];
	string user_cmd;
	struct stat fileStat;
	bool showHidden = false;

	if (user_cmd == "ls -a") showHidden = true;

	while (1) {
		getcwd(cwd, sizeof(cwd));
        cout << endl << cwd << "> ";

	    getline(cin, user_cmd);
        if (user_cmd.substr(0, 2)  == "ls") {
            DIR * dir = opendir(cwd);
            
			if (!dir) {
            	cout << "Error opening directory " << cwd << endl;
                return 1;
            }
            
			struct dirent * dir_entry;
            int p = 0, i=0;

            while ((dir_entry = readdir(dir)) != 0) // READ
                names[i++] = dir_entry->d_name;

			// SORT
			sort(names, i);

			// display directory content
			// for (int j=0; j<i; j++) {
			// 	if (names[j][0] == '.') continue; // skip '.'

            //     p += names[j].length();

            //     if (p > 80) { 
			// 		cout << endl; p =0; 
			// 	}

            //     cout << names[j] << "  ";
            // }

			for (int j = 0; j < i; j++) {
				if (!showHidden && names[j][0] == '.') continue; // skip '.'
				
				string fullPath = string(cwd) + "/" + names[j];

				if (lstat(fullPath.c_str(), &fileStat) == -1) {
					cout << "Error" << endl;
					continue;
	    		}

				cout << fileType(fileStat.st_mode)
					 << formatPermissions(fileStat.st_mode) << "  "
					 << setw(8) << fileStat.st_size << "  "
					 << formatTime(fileStat.st_mtime) << "  "
					 << names[j] << endl;
			}
		}
		if (user_cmd == "exit") break;
	}
	return 0;
}
