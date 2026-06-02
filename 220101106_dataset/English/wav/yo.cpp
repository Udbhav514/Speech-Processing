#include <iostream>
#include <fstream>
#include <cstdio>  // for remove()
#include <cstring> // for strcpy()
#include <string>
#include <cstdlib> // for system()

using namespace std;

int main()
{
    for (int digit = 0; digit <= 9; ++digit)
    {
        for (int i = 2; i <= 40; ++i)
        {
            if (i % 3 == 1)
            {
                char srcWav[100], srcTxt[100];
                char dstWav[100], dstTxt[100];

                // Source (index 1)
                sprintf(srcWav, "220101106_E_%d_1.wav", digit);
                sprintf(srcTxt, "220101106_E_%d_1.txt", digit);

                // Destination (index i)
                sprintf(dstWav, "220101106_E_%d_%d.wav", digit, i);
                sprintf(dstTxt, "220101106_E_%d_%d.txt", digit, i);

                // Delete old destination files (if they exist)
                remove(dstWav);
                remove(dstTxt);

                // Copy new ones
                string cmd1 = "copy \"" + string(srcWav) + "\" \"" + string(dstWav) + "\" >nul";
                string cmd2 = "copy \"" + string(srcTxt) + "\" \"" + string(dstTxt) + "\" >nul";

                system(cmd1.c_str());
                system(cmd2.c_str());

                // Print log
                cout << "Replaced " << dstWav << " with " << srcWav << endl;
                cout << "Replaced " << dstTxt << " with " << srcTxt << endl;
            }
        }
    }

    cout << "All replacements done successfully." << endl;
    return 0;
}
