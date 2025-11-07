struct Posicion {
    int x;
    int y;
};

struct InfoAuto {
    Posicion pos;
    int tipo;
    float tarifa;
    string placa<>;  // Cambiado de <7> a <>
};

struct TerminarViajeArgs {
    Posicion pos_final;
    float costo;
    string placa<>;  // Cambiado de <7> a <>
};

struct InfoServicio {
    int viajesRealizados;
    int autosLibres;
    float ganancia;
};

program UBERPROG {
    version UBERVERS {
        InfoAuto SOLICITARVIAJE(Posicion) = 1;
        void TERMINARVIAJE(TerminarViajeArgs) = 2;
        InfoServicio ESTADOSERVICIO(void) = 3;
    } = 1;
} = 0x20000001;