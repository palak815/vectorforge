#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
using namespace std;

struct Row { double recall, ms; };

void begin(ofstream& f, const string& title, const string& yLabel) {
    f << "<svg xmlns='http://www.w3.org/2000/svg' width='640' height='420' font-family='Arial' font-size='13'>\n"
      << "<rect width='640' height='420' fill='white'/>\n"
      << "<text x='320' y='30' text-anchor='middle' font-size='18'>" << title << "</text>\n"
      << "<text x='20' y='60'>" << yLabel << "</text>\n"
      << "<line x1='60' y1='70' x2='60' y2='350' stroke='black'/>\n"
      << "<line x1='60' y1='350' x2='600' y2='350' stroke='black'/>\n";
}

void text(ofstream& f, double x, double y, const string& s, const string& color = "black") {
    f << "<text x='" << x << "' y='" << y << "' text-anchor='middle' fill='" << color << "'>" << s << "</text>\n";
}

string num(double v) {
    ostringstream s;
    s.precision(3);
    s << v;
    return s.str();
}

int main() {
    ifstream in("benchmarks/results.csv");
    if (!in) {
        cout << "benchmarks/results.csv not found\n";
        return 1;
    }

    map<int, map<string, Row>> data;  // data[vectors][method]
    string line;
    getline(in, line);  // header
    while (getline(in, line)) {
        stringstream ss(line);
        string n, method, recall, ms;
        getline(ss, n, ',');
        getline(ss, method, ',');
        getline(ss, recall, ',');
        getline(ss, ms, ',');
        data[stoi(n)][method] = {stod(recall), stod(ms)};
    }

    const string colors[] = {"#1f77b4", "#ff7f0e", "#2ca02c"};

    // Graph 1: recall vs nprobe
    ofstream a("benchmarks/recall.svg");
    begin(a, "Recall vs nprobe", "Recall (%)");
    for (int r = 0; r <= 100; r += 25) text(a, 40, 354 - r * 2.8, to_string(r));
    const int probes[] = {1, 5, 10, 20};
    for (int i = 0; i < 4; i++) text(a, 100 + i * 150, 370, "nprobe " + to_string(probes[i]));
    int s = 0;
    for (auto& [n, methods] : data) {
        string color = colors[s % 3], points;
        for (int i = 0; i < 4; i++) {
            double x = 100 + i * 150;
            double y = 350 - methods["nprobe " + to_string(probes[i])].recall * 2.8;
            points += to_string(x) + "," + to_string(y) + " ";
            a << "<circle cx='" << x << "' cy='" << y << "' r='4' fill='" << color << "'/>\n";
        }
        a << "<polyline points='" << points << "' fill='none' stroke='" << color << "' stroke-width='2'/>\n";
        text(a, 180 + s * 150, 400, to_string(n) + " vectors", color);
        s++;
    }
    a << "</svg>\n";

    // Graph 2: time per query
    ofstream b("benchmarks/speed.svg");
    begin(b, "Time per query: brute-force vs IVF", "Time (ms)");
    double top = 0;
    for (auto& [n, methods] : data) top = max(top, methods["brute"].ms);
    int g = 0;
    for (auto& [n, methods] : data) {
        double values[] = {methods["brute"].ms, methods["nprobe 5"].ms};
        for (int i = 0; i < 2; i++) {
            double h = values[i] / top * 250;
            double x = 100 + g * 180 + i * 60;
            b << "<rect x='" << x << "' y='" << 350 - h << "' width='55' height='" << h
              << "' fill='" << colors[i] << "'/>\n";
            text(b, x + 27, 344 - h, num(values[i]));
        }
        text(b, 157 + g * 180, 370, to_string(n) + " vectors");
        g++;
    }
    text(b, 230, 400, "Brute-force", colors[0]);
    text(b, 420, 400, "IVF (nprobe 5)", colors[1]);
    b << "</svg>\n";

    cout << "Saved benchmarks/recall.svg and benchmarks/speed.svg\n";
}