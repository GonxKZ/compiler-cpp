namespace colores {
enum class Color : unsigned char { Rojo, Verde, Azul };

int codigo(Color c) {
    switch (c) {
        case Color::Rojo: return 1;
        case Color::Verde: return 2;
        case Color::Azul: break;
    }
    return 3;
}
}  // namespace colores

int main() {
    using colores::Color;
    return colores::codigo(Color::Verde);
}
