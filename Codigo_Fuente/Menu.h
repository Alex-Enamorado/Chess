#ifndef MENU_H
#define MENU_H

// Menu principal en consola.
class Menu {
private:
    void mostrarOpciones() const;
    int leerOpcion(int minimo, int maximo) const;
    void mostrarInstrucciones() const;
    void proximamente(const char* nivel) const;

public:
    Menu();
    ~Menu();

    void ejecutar();
};

#endif // MENU_H
