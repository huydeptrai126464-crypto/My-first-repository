#include<iostream>
#include<cstdlib>
#include<ctime>
#include<fstream>
using namespace std;
class model {
public:
float w1, w2;
float b;
model() {
w1 = 0.5f;
w2 = 0.5f;
b = 0.0f;
}
void training(float x,float y,float target,float lr) {
float pred = w1 * x + w2 * y + b;
float error = pred - target;

this->w1 -= lr * error * x;
this->w2 -= lr * error * y;
this->b = this->b - lr * error;
cout <<"problem: " << target << " pred: " << pred << " error: " << error << endl;
}
void save(const char filename[]) {
ofstream out(filename, ios::binary);
out.write(reinterpret_cast<const char*>(&w1), sizeof(w1));
out.write(reinterpret_cast<const char*>(&w2), sizeof(w2));
out.write(reinterpret_cast<const char*>(&b), sizeof(b));
}
void load(const char filename[]) {
ifstream in(filename, ios::binary);
if(!in) return;
in.read(reinterpret_cast<char*>(&w1), sizeof(w1));
in.read(reinterpret_cast<char*>(&w2), sizeof(w2));
in.read(reinterpret_cast<char*>(&b), sizeof(b));
}
};
int main() {
model m;
srand(time(NULL));
m.w1 = (float)rand() / (float)RAND_MAX;
m.w2 = (float)rand() / (float)RAND_MAX;
float lr = 0.005f;

m.load("weights.bin");
for(int i = 0;i < 1000000; i++) {
float x = rand() % 10;
float y = rand() % 10;
float target = x + y;
m.training(x, y, target, lr);
cout << "epoch" << i + 1 << endl;
}
m.save("weights.bin");
return 0;
}
