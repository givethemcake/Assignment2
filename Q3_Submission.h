#pragma once


#include<iostream>
//#include<windows.h>
#include<fstream>
using namespace std;

struct Points {
    char screen[171][171];
    float** Anchor_positions = nullptr;
    int** Link_pairs = nullptr;

    //const float Anchor_positions[8][3] = {
    //    {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
    //    {-1,-1,1}, {1,-1,1}, {1,1,1}, {-1,1,1}
    //};
     int anchor_count = 8;

    //const int Link_pairs[12][2] = {
    //    {0,1}, {1,2}, {2,3}, {3,0},
    //    {4,5}, {5,6}, {6,7}, {7,4},
    //    {0,4}, {1,5}, {2,6}, {3,7}
    //};
     int link_count = 12;

    Points()
    {
        
     
            if (readFile()) {
               /* cout << "File Loaded Successfully!" << endl;
                cin.get();*/
                return;
            }
            else {
                cout << "File Read Failed!" << endl;
                cin.get();
                exit(0);
            }
          
      
       // readFile();
       /* if (readFile()) cout << "File Loaded ";
        else cout << "Failed to Load File ";
        cin.get();*/
    }

    ~Points()
    {

        if (Anchor_positions != nullptr) {
            for (int i = 0; i < anchor_count; i++) {
                delete[] Anchor_positions[i];
            }
            delete[] Anchor_positions;
        }

        if (Link_pairs != nullptr) {
            for (int i = 0; i < link_count; i++) {
                delete[] Link_pairs[i];
            }
            delete[] Link_pairs;
        }
    }

    bool IgnoreChar(char ch )
    {
        if (ch == EOF) return false;

        if(!(ch>='0'&&ch<='9')) return true;
        else return false;
    }

    bool isSemiColon(char ch)
    {
        if (ch == EOF) return false;

        if (ch == ';') return true;
        else return false;
    }

    bool isDelimeter(char ch,char delim)
    {
        if (ch == EOF) return false;

        if (ch == delim) return true;
        else return false;
    }

    void resetFile(fstream& File)
    {
        if (!File.is_open()) return;

        File.seekg(ios::beg);
        File.clear();
        return;
    }

   bool readFile()
    {
        fstream File;
        File.open("dancingsatelite.txt");
        char ch;

        //get count for anchor pos 
        do
        {
            File.get(ch);
        } while (!isSemiColon(ch));

        if (ch == EOF) return false;
        
        do
        {
            File.get(ch);
        } while (IgnoreChar(ch));

        if (ch == EOF) return false;
        
        //ch now contains first digit of anchor_Count
        //need to build anchor Count now 
        int AnchorCount = 0;

        int pos = 1;
        while (!IgnoreChar(ch)) //while ch contains integers
        {
            AnchorCount += (ch-'0') * (pos);
            pos *= 10;
            File.get(ch);
        } //anchor contains Anchor Count but backwards
        //ch contains the semi colon after 51 in txt 

        int temp=0;
        while (AnchorCount > 0)
        {
            int digit = AnchorCount % 10;
            temp*= 10;
            temp +=digit;
            //pos *= 10;
            AnchorCount /= 10;
        }
        AnchorCount = temp;

        if (AnchorCount != 0) this->anchor_count = AnchorCount;
        //now ignore current semicolon get to next semicolon 
        File.get(ch);
        if (ch == EOF) return false;

        do
        {
            File.get(ch);
        } while (!isSemiColon(ch));

        do
        {
            File.get(ch);
        } while (IgnoreChar(ch));

        if (ch == EOF) return false;

        int LinkCount = 0;
        pos = 1;
        while (!IgnoreChar(ch)) //while ch contains integers
        {
            LinkCount += (ch - '0') * (pos);
            pos *= 10;
            File.get(ch);
        } //anchor contains Anchor Count but backwards
        //ch contains the semi colon after 51 in txt 

        temp = 0;
        while (LinkCount > 0)
        {
            int digit = LinkCount % 10;
            temp *= 10;
            temp += digit;
            //pos *= 10;
            LinkCount /= 10;
        }
        LinkCount = temp;
        if (LinkCount != 0) this->link_count = LinkCount;
        //now repeat for

        resetFile(File);

        //read file again storing all values into arr
        //read until first opening brace then store all values into arr until u ;
        File.get(ch);
        
        while (!isDelimeter(ch, '{'))
        {
            File.get(ch);
        }

        //now inside first arr 
        //set up dynamic arr
        float** Anchor_positions = new float* [anchor_count];
        for (int i = 0; i < anchor_count; i++) Anchor_positions[i] = new float[3];

        for (int i = 0; i < anchor_count; i++)
        {
            while (File.get(ch) && !isDelimeter(ch, '{')); 
            //place the file cursor at the start of sub arr in pos arr

            for (int j = 0; j < 3; j++)
            {
                
                File >> Anchor_positions[i][j];

                if (File.peek() == ',' || File.peek() == '}') {
                    File.ignore();
                }
            }
        }// ch contains } at the end of the pos arr

        while (File.get(ch) && !isDelimeter(ch, ';')); 
        while (File.get(ch) && !isDelimeter(ch, ';'));//get to the end of the of the Anchor-count statement

        while (File.get(ch) && !isDelimeter(ch, '{'));//get to start of link-pairs statement

        int** Link_pairs = new int*[LinkCount];
        for (int i = 0; i < LinkCount; i++) Link_pairs[i] = new int[2];


        for (int i = 0; i < LinkCount; i++)
        {
            while (File.get(ch) && !isDelimeter(ch, '{'));
            //place the file cursor at the start of sub arr in pos arr

            for (int j = 0; j < 2; j++)
            {

                File >> Link_pairs[i][j];

                if (File.peek() == ',' || File.peek() == '}') {
                    File.ignore();
                }
            }
        }// ch contains } at the end of the pos arr

        this->Anchor_positions = Anchor_positions;
        this->Link_pairs = Link_pairs;

        File.close();
        return true;
    }

}p;

class Render {

public:

    long double Power(double x, int exponent)
    {
        long  double temp = x;
        for (int i = 1; i < exponent; i++)
            temp *= x;
        return temp;
    }

    double factorial(int n) {
        if (n <= 1)  return 1;
        else return n * factorial(n - 1);
    }

    double Sin(double x)
    {
        const double pi = 3.14159265;

        //ensure taylor series give accurate results

        while (x > pi)
            x -= 2 * pi;

        while (x < -pi)
            x += 2 * pi;

        double result = 0;
        int sign = 1;

        for (int i = 1; i < 12; i += 2)
        {
            result += sign * (Power(x, i)) / factorial(i);
            sign *= -1;
        }
        return result;
    }

    double cos(double x)
    {
        const double pi = 3.14159265;
        return Sin(x + pi / 2.0);
    }

    void RotateX(float& x, float& y, float& z, double angle) //rotate across x axis
    {
        x = x;

        float tempY = y * cos(angle) - z * Sin(angle);
        float tempZ = y * Sin(angle) + z * cos(angle);
        y = tempY;
        z = tempZ;


    }

    void RotateY(float& x, float& y, float& z, double angle)
    {
        y = y;
        //cant use old x in z calcs
        float tempX = x * cos(angle) + z * Sin(angle);
        float tempZ = -x * Sin(angle) + z * cos(angle);
        x = tempX;
        z = tempZ;
    }

    void project(float x, float y, float z, int& screenX, int& screenY)
    {
        float dist = 3.0f;  //distance of observer from screen x point of projection      
        float scale = 45.0f;

        static int offset = 25; //center cube

        screenX = (int)(x / (z + dist) * scale) + offset;
        screenY = (int)(y / (z + dist) * scale) + offset;
        /*offset++;
        if (offset > 35) offset = 20;*/
    }

    void plot(int x, int y, char ch)
    {
        // 033 start of escape 
        // row,col
        // H = move cursor to cords 
        if (x < 0 || x >= 170 || y < 0 || y >= 171) return;
        p.screen[y][x] = ch;
        //cout << "\033[" << y + 1 << ";" << x + 1 << "H" << ch;
    }

    int abs(int x)
    {
        if (x < 0)
            return -x;
        return x;
    }

    void plotLine(int x0, int y0, int x1, int y1) //all ints cuz discreete vals
    {
        int dx = abs(x1 - x0);
        int sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0);
        int  sy = y0 < y1 ? 1 : -1;
        int error = dx + dy;
        while (true) {
            plot(x0, y0, '*');
            int e2 = 2 * error;
            if (e2 >= dy) {
                if (x0 == x1) break;
                error = error + dy;
                x0 = x0 + sx;
            }
            if (e2 <= dx) {
                if (y0 == y1) break;
                error = error + dx;
                y0 = y0 + sy;
            }

        }

    }

    /*plotLine(x0, y0, x1, y1)
        dx = abs(x1 - x0)
        sx = x0 < x1 ? 1 : -1
        dy = -abs(y1 - y0)
        sy = y0 < y1 ? 1 : -1
        error = dx + dy

        while true
            plot(x0, y0)
            e2 = 2 * error
            if e2 >= dy
                if x0 == x1 break
                error = error + dy
                x0 = x0 + sx
            end if
            if e2 <= dx
                if y0 == y1 break
                error = error + dx
                y0 = y0 + sy
            end if
        end while*/ //general idea

    void ClearScreen()
    {
        
        for (int y = 0; y < 171; y++) {
            for (int x = 0; x < 170; x++) p.screen[y][x] = ' ';
            p.screen[y][170] = '\0';
        }
    }

    void Run()
    {
        if (p.Anchor_positions == nullptr || p.Link_pairs == nullptr) {
            cout << "error loading file " << endl;
            return;
        }

      
        cout << "\033[2J";   // clear screen
        cout << "\033[?25l"; // hide cursor

        int sx0, sy0, sx1, sy1;
        double angleWithX = 0.0, angleWithY = 0.0;


        while (1) {
            ClearScreen();

            for (int i = 0; i < p.link_count; i++)
            {/*
                i++;
                if(i%60)*/
               
              
                int a = p.Link_pairs[i][0];  //get the cords of the points in positions arr
                int b = p.Link_pairs[i][1];


                float x0 = p.Anchor_positions[a][0];//get points
                float y0 = p.Anchor_positions[a][1];
                float z0 = p.Anchor_positions[a][2];

                float x1 = p.Anchor_positions[b][0]; //get points for b
                float y1 = p.Anchor_positions[b][1];
                float z1 = p.Anchor_positions[b][2];

                // project both to 2D screen coords
                RotateX(x0, y0, z0, angleWithX);
                RotateY(x0, y0, z0, angleWithY);
                RotateX(x1, y1, z1, angleWithX);
                RotateY(x1, y1, z1, angleWithY);

                project(x0, y0, z0, sx0, sy0);
                project(x1, y1, z1, sx1, sy1);
                // cout << "\033[1;1H" << "sx0=" << sx0 << " sy0=" << sy0 << "  ";
                 // draw the line
                plotLine(sx0, sy0, sx1, sy1);



            }

            cout << "\033[H";
            for (int y = 0; y < 50; y++)
                cout << p.screen[y] << "\n";
            cout.flush();

            angleWithX += 0.001;
            angleWithY += 0.0015;
        
        }
    }
};