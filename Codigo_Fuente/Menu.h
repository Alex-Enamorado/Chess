#ifndef MENU_H
#define MENU_H

class Menu {
private:
    void mostrarOpciones() const;
    int leerOpcion() const;
    void mostrarInstrucciones() const;

public:
    void ejecutar();
};

#endif
