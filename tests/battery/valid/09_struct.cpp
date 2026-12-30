struct Punto {
    int x;
    int y;
};

int main() {
    Punto p{1, 2};
    Punto* q = &p;
    q->x = 5;
    return p.x + q->y;
}
