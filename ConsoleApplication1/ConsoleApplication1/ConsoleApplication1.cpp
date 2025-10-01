// TP1V1_K1023G3_CHEJO BRIAN .CPP
// Fecha entrega: 29/08/2025, Version 1
// Objetivo: Simulacion de compra en supermercado, procesar lista, emitir ticket y listado por rubro
// Curso: Algoritmos y Estructuras de Datos, Dia: Viernes, Turno: Noche, Grupo 3
// Integrantes: Chejo Brian
// Compilador: Borland C++ V.5.5

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdlib.h>
#include <fstream>
#include <iomanip>
#include <time.h>
#include <sstream>

using namespace std;

// Constantes
const int MAX_ARTICULOS = 10000;
const int MAX_COMPRAS = 100;
const int MAX_RUBROS = 15;
const int MAX_PORC_OFERTAS = 14;
const int MAX_DESC_ART = 31;
const int MAX_DESC_RUBRO = 21;
const int MAX_UNI_MED = 11;
const char* PROMO_NAMES[] = { "SinPromo", "Promo", "Marca", "Jub.", "Comu.", "MercPago", "ANSES" };

// Estructuras de datos
struct Articulo {
    int CodArt;
    short CodRubro;
    char DescripArt[MAX_DESC_ART];
    unsigned short StockAct;
    float PreUni;
    char UniMed[MAX_UNI_MED];
    short PorcOfertas[MAX_PORC_OFERTAS];
};

struct IndDescripArt {
    char DescripArt[MAX_DESC_ART];
    int PosArt;
    bool Estado;
};

struct ListaCompra {
    char DescripArt[MAX_DESC_ART];
    short CantReq;
    short CantComprada;
};

struct Rubro {
    short CodRubro;
    char DescripRubro[MAX_DESC_RUBRO];
};

struct RubroPos {
    short CodRubro;
    int PosArt;
};

// Prototipos de funciones
void Abrir(fstream& art, ifstream& descripArt, ifstream& rubros, ifstream& comp);
void Cerrar(fstream& art, ifstream& descripArt, ifstream& rubros, ifstream& comp);
bool LeerArt(fstream& f, Articulo& a);
bool LeerIndDescripArt(ifstream& f, IndDescripArt& i);
bool LeerRubros(ifstream& f, Rubro& r);
bool LeerListaCompras(ifstream& f, ListaCompra& c);
void VolcarArchivos(fstream& art, ifstream& ind, ifstream& rub, ifstream& comp,
    IndDescripArt tInd[], ListaCompra tComp[], RubroPos tRubPos[], Rubro tRub[],
    int& cantInd, int& cantComp, int& cantRubPos);
void CabeceraTicket(int& ds);
void PieTicket(float impTot, float impTotDesto, float impTotConDesto);
void OrdxBur(RubroPos tbl[], int card);
void IntCmb(RubroPos& elem1, RubroPos& elem2);
void ActLinea(fstream& f, Articulo a, short posArt);
int BusBinVec(IndDescripArt tInd[], char clv[], int ult);
char* Replicate(char car, unsigned n);
long GetTime(int& hora, int& min, int& seg);
long GetDate(int& year, int& mes, int& dia, int& diaSem);
void ProcCompras(ListaCompra tComp[], int cantComp, IndDescripArt tInd[], int cantInd, fstream& art);
void EmitirTicket(ListaCompra tComp[], int cantComp, IndDescripArt tInd[], int cantInd, fstream& art);
void EmitirArt_x_Rubro(RubroPos tRubPos[], int cantRubPos, Rubro tRub[], fstream& art);

int main()
{
    fstream articulos;
    ifstream indDescripArt, rubros, listaCompras;
    FILE* fp;
    freopen_s(&fp, "Ticket.txt", "w", stdout);

    IndDescripArt tablaIndDescripArt[MAX_ARTICULOS];
    ListaCompra tablaListaCompras[MAX_COMPRAS];
    RubroPos tablaRubroPos[MAX_ARTICULOS];
    Rubro tablaRubros[MAX_RUBROS];
    int cantIndDescripArt = 0, cantListaCompras = 0, cantRubroPos = 0;

    Abrir(articulos, indDescripArt, rubros, listaCompras);
    VolcarArchivos(articulos, indDescripArt, rubros, listaCompras,
        tablaIndDescripArt, tablaListaCompras, tablaRubroPos, tablaRubros,
        cantIndDescripArt, cantListaCompras, cantRubroPos);

    ProcCompras(tablaListaCompras, cantListaCompras, tablaIndDescripArt, cantIndDescripArt, articulos);

    EmitirTicket(tablaListaCompras, cantListaCompras, tablaIndDescripArt, cantIndDescripArt, articulos);

    EmitirArt_x_Rubro(tablaRubroPos, cantRubroPos, tablaRubros, articulos);
    Cerrar(articulos, indDescripArt, rubros, listaCompras);

    return 0;
}

void Abrir(fstream& art, ifstream& descripArt, ifstream& rubros, ifstream& comp) {
    art.open("Articulos.txt", ios::in | ios::out);
    descripArt.open("IndDescripArt.txt", ios::in);
    rubros.open("Rubros.txt", ios::in);
    comp.open("ListaCompras.txt", ios::in);

    if (!art.is_open() || !descripArt.is_open() || !rubros.is_open() || !comp.is_open())
        cout << "Error al abrir los archivos" << endl;
}

void Cerrar(fstream& art, ifstream& descripArt, ifstream& rubros, ifstream& comp) {
    art.close();
    descripArt.close();
    rubros.close();
    comp.close();
    if (art.is_open() || descripArt.is_open() || rubros.is_open() || comp.is_open())
        cout << " Uno o varios archivos no se cerraron correctamente" << endl;
}

bool LeerArt(fstream& f, Articulo& a) {
    f >> a.CodArt;
    f >> a.CodRubro;
    f.ignore();
    f.get(a.DescripArt, MAX_DESC_ART);
    f.ignore();
    f >> a.StockAct;
    f >> a.PreUni;
    f.ignore();
    f.get(a.UniMed, MAX_UNI_MED);
    f.ignore();
    for (int i = 0; i < MAX_PORC_OFERTAS; ++i) {
        f >> a.PorcOfertas[i];
    }
    return f.good();
}

bool LeerIndDescripArt(ifstream& f, IndDescripArt& i) {
    static short cant = 0;
    f.seekg(cant * 43);
    f.get(i.DescripArt, MAX_DESC_ART);
    f.ignore();
    f >> i.PosArt;
    f.ignore();
    f >> i.Estado;
    cant++;
    return f.good();
}

bool LeerRubros(ifstream& f, Rubro& r) {
    f >> r.CodRubro;
    f.ignore();
    f.get(r.DescripRubro, MAX_DESC_RUBRO);
    return f.good();
}

bool LeerListaCompras(ifstream& f, ListaCompra& c) {
    static short cant = 0;
    f.seekg(cant * 35);
    f.get(c.DescripArt, MAX_DESC_ART);
    f.ignore();
    f >> c.CantReq;
    c.CantComprada = 0;
    cant++;
    return f.good();
}

void VolcarArchivos(fstream& art, ifstream& indF, ifstream& rub, ifstream& comp,
                    IndDescripArt tInd[], ListaCompra tComp[], RubroPos tRubPos[],
                    Rubro tRub[],int& cantInd, int& cantComp, int& cantRubPos) {

    // Cargar IndDescripArt
    IndDescripArt ind;
    while (LeerIndDescripArt(indF, ind) && cantInd < MAX_ARTICULOS) {
        tInd[cantInd++] = ind;
    }

    // Cargar ListaCompras
    ListaCompra compItem;
    while (LeerListaCompras(comp, compItem) && cantComp < MAX_COMPRAS) {
        tComp[cantComp++] = compItem;
    }

    // Cargar Rubros
    Rubro rubro;
    int i = 0;
    while (LeerRubros(rub, rubro) && i < MAX_RUBROS) {
        tRub[i++] = rubro;
    }

    // Ordenar tInd por DescripArt
    for (int i = 0; i < cantInd - 1; i++) {
        for (int j = 0; j < cantInd - i - 1; j++) {
            if (strcmp(tInd[j].DescripArt, tInd[j + 1].DescripArt) > 0) {
                IndDescripArt temp = tInd[j];
                tInd[j] = tInd[j + 1];
                tInd[j + 1] = temp;
            }
        }
    }

    // Cargar RubroPos desde Articulos
    Articulo artItem;
    art.seekg(0, ios::beg);
    int pos = 0;
    while (LeerArt(art, artItem) && cantRubPos < MAX_ARTICULOS) {
        tRubPos[cantRubPos].CodRubro = artItem.CodRubro;
        tRubPos[cantRubPos].PosArt = pos++;
        cantRubPos++;
    }
    OrdxBur(tRubPos, cantRubPos);
}

void CabeceraTicket(int& ds) {
    int year, mes, dia, hora, min, seg;
    long fecha = GetDate(year, mes, dia, ds);
    long horaLong = GetTime(hora, min, seg);
    const char* dias[] = { "domingo", "lunes", "martes", "miercoles", "jueves", "viernes", "sabado" };

    cout << "K O T T O" << endl;
    cout << "Yo te reconozco" << endl;
    cout << "SUC 170" << endl;
    cout << Replicate('X', 15) << " 9999" << endl;
    cout << Replicate('X', 6) << endl;
    cout << "C.U.I.T. 99-99999999-9" << endl;
    cout << "Fecha: " << dias[ds - 1] << " " << setfill('0') << setw(2) << dia << "/"
        << setw(2) << mes << "/" << year << endl;
    cout << "Hora: " << setw(2) << hora << ":" << setw(2) << min << ":" << setw(2) << seg << endl;
    cout << "Nro. Ticket: 9999-99999999" << endl;
    cout << "Nro. Caja: 9999" << endl;
    cout << Replicate('-', 40) << endl;
    cout << "F A C T U R A - B" << endl;
    cout << "ORIGINAL" << endl;
    cout << Replicate('-', 40) << endl;
}

void PieTicket(float impTot, float impTotDesto, float impTotConDesto) {
    cout << fixed << setprecision(2);
    cout << "SubTot. sin descuentos....:               $ " << impTot << endl;
    cout << "Descuentos por promociones:          $ " << -impTotDesto << endl;
    cout << Replicate('=', 40) << endl;
    cout << "T O T A L                                        $ " << impTotConDesto << endl;
    cout << Replicate('=', 40) << endl;
    cout << "Su pago con Tipo Pago:                    $ " << impTotConDesto << endl;
    cout << "Su vuelto:                                          $ " << 9.99 << endl;
    cout << "G R A C I A S  P O R  S U  C O M P R A" << endl;
    cout << "Para consultas, sugerencias o reclamos" << endl;
    cout << "comunicarse al correo infoKotto.com.ar" << endl;
}

void OrdxBur(RubroPos tbl[], int card) {
    for (int i = 0; i < card - 1; i++) {
        for (int j = 0; j < card - i - 1; j++) {
            if (tbl[j].CodRubro > tbl[j + 1].CodRubro) {
                IntCmb(tbl[j], tbl[j + 1]);
            }
        }
    }
}

void IntCmb(RubroPos& elem1, RubroPos& elem2) {
    RubroPos temp = elem1;
    elem1 = elem2;
    elem2 = temp;
}

int BusBinVec(IndDescripArt tInd[], char clv[], int ult) {
    int ini = 0, fin = ult - 1, medio;
    while (ini <= fin) {
        medio = (ini + fin) / 2;
        int cmp = strcmp(tInd[medio].DescripArt, clv);
        if (cmp == 0) {
            return medio;
        }
        if (cmp < 0) {
            ini = medio + 1;
        }
        else {
            fin = medio - 1;
        }
    }
    return -1;
}

char* Replicate(char car, unsigned n) {
    static char result[100];
    for (unsigned i = 0; i < n && i < 99; i++) {
        result[i] = car;
    }
    result[n < 100 ? n : 99] = '\0';
    return result;
}

long GetTime(int &hora, int &min, int &seg) {
  time_t     rawtime;
  struct tm *timeinfo;

  time ( &rawtime );
  timeinfo = localtime ( &rawtime );
  hora = timeinfo->tm_hour;
  min = timeinfo->tm_min;
  seg = timeinfo->tm_sec;
  return timeinfo->tm_hour * 10000 + timeinfo->tm_min * 100 + timeinfo->tm_sec;
} // GetTime

long GetDate(int &year, int &mes, int &dia, int &diaSem) {
  time_t     rawtime;
  struct tm *timeinfo;

  time ( &rawtime );
  timeinfo = localtime ( &rawtime );
  year = 1900 + timeinfo->tm_year;
  mes  = 1 + timeinfo->tm_mon;
  dia  = timeinfo->tm_mday;
  diaSem   = 1 + timeinfo->tm_wday;
  return (1900 + timeinfo->tm_year) * 10000 + (1 + timeinfo->tm_mon) * 100 + timeinfo->tm_mday;
} // GetDate

void ActLinea(fstream& f, Articulo a, short posArt) {
    Articulo aux;
    short i = 0;
    f.clear();
    f.seekg(posArt * 109);
    LeerArt(f, aux);
    f.seekp(posArt * 109);
    f << setfill('0');
    f << setw(8) << aux.CodArt << " " << setw(2) << aux.CodRubro << " "
        << left << setw(30) << aux.DescripArt << " " << right
        << setw(4) << a.StockAct << " " << right << setw(7) << aux.PreUni << " "
        << left << setw(10) << aux.UniMed << " " << aux.PorcOfertas[i];
    f << setfill(' ');
    for (i = 1; i < MAX_PORC_OFERTAS; i++) {
        f << " " << right << setw(2) << aux.PorcOfertas[i];
    }
}

void ProcCompras(ListaCompra tComp[], int cantComp, IndDescripArt tInd[], int cantInd, fstream& art) {
    Articulo a;
    art.clear();
    art.seekg(0, ios::beg);
    long recordSize = 109; 
    for (int i = 0; i < cantComp; i++) {
        int pos = BusBinVec(tInd, tComp[i].DescripArt, cantInd);
        if (pos != -1 && tInd[pos].Estado == true) {
            art.seekg(tInd[pos].PosArt*recordSize); 
            if (LeerArt(art, a)) {
                if (a.StockAct >= tComp[i].CantReq) {
                    tComp[i].CantComprada = tComp[i].CantReq;
                    a.StockAct -= tComp[i].CantReq;
                }
                else {
                    tComp[i].CantComprada = a.StockAct;
                    a.StockAct = 0;
                }
                short ps = tInd[pos].PosArt;
                ActLinea(art, a, ps);
            }
        }
        else {
            tComp[i].CantComprada = 0;
        }
    }
}

void EmitirTicket(ListaCompra tComp[], int cantComp, IndDescripArt tInd[], int cantInd, fstream& art) {
    float impTot = 0.0; // Total sin descuentos
    float impTotDesto = 0.0; // Total descuentos
    int ds; // Día de la semana

    // Imprimir cabecera
    CabeceraTicket(ds);

    // Procesar cada compra en ListaCompras
    for (int i = 0; i < cantComp; ++i) {
        // Buscar artículo en IndDescripArt
        int pos = BusBinVec(tInd, tComp[i].DescripArt, cantInd);
        if (pos == -1 || !tInd[pos].Estado) {
            // Artículo no encontrado o inactivo, CantComprada = 0
            tComp[i].CantComprada = 0;
            continue;
        }

        // Posicionar el archivo en la línea correspondiente
        art.clear();
        art.seekg(0, ios::beg);
        Articulo a;
        for (int j = 0; j <= tInd[pos].PosArt; ++j) {
            if (!LeerArt(art, a)) {
                tComp[i].CantComprada = 0;
                continue;
            }
        }

        // Calcular cantidad comprada
        short cantComprada;
        if (tComp[i].CantReq <= a.StockAct) {
            cantComprada = tComp[i].CantReq;
        }
        else {
            cantComprada = a.StockAct;
        }
        tComp[i].CantComprada = cantComprada;

        // Calcular importe y descuento
        float impItem = cantComprada * a.PreUni;
        float impDesto = 0.0;

        // Buscar descuento aplicable para el día
        for (int j = 0; j < MAX_PORC_OFERTAS; j += 2) {
            if (a.PorcOfertas[j] == ds && strcmp(PROMO_NAMES[a.PorcOfertas[j]], "SinPromo") != 0) {
                impDesto = (impItem * a.PorcOfertas[j + 1]) / 100.0;
                break;
            }
        }

        // Actualizar totales
        impTot += impItem;
        impTotDesto += impDesto;

        // Imprimir detalles del ítem
		cout << setfill(' ');
        cout << fixed << setprecision(2);
        cout << setw(2) << cantComprada << " x $ " << setw(7) << a.PreUni << endl;
        cout << left << setw(30) << a.DescripArt << right << a.UniMed << endl;
        cout << setw(8) << a.CodArt << setw(35) << "$ " << impItem << endl;
        if (impDesto > 0) {
            for (int j = 0; j < MAX_PORC_OFERTAS; j += 2) {
                if (a.PorcOfertas[j] == ds && strcmp(PROMO_NAMES[a.PorcOfertas[j]], "SinPromo") != 0) {
                    cout << left << setw(10) << PROMO_NAMES[a.PorcOfertas[j]]
                        << setw(3) << a.PorcOfertas[j + 1]
                        << setw(34) << right << "$ " << -impDesto << endl;
                    break;
                }
            }
        }
        cout << endl;
    }

    // Imprimir pie
    PieTicket(impTot, impTotDesto, impTot - impTotDesto);
}

void EmitirArt_x_Rubro(RubroPos tRubPos[], int cantRubPos, Rubro tRub[], fstream& art) {
    cout << Replicate('-', 100) << endl;
    cout << "                       Listado de Articulos ordenados por Codigo de Rubro" << endl;
    cout << Replicate('=', 100) << endl;

    short currentRubro = -1;
    long recordSize = 112;  // Corregido

    for (int i = 0; i < cantRubPos; i++) {
        if (tRubPos[i].CodRubro != currentRubro) {
            currentRubro = tRubPos[i].CodRubro;
            for (int j = 0; j < MAX_RUBROS; j++) {
                if (tRub[j].CodRubro == currentRubro) {
                    cout << setfill(' ');
                    cout << "Cod. Rubro: " << setw(2) << currentRubro << " " << tRub[j].DescripRubro << endl;
                    cout << "Cod.Art. Descripcion                    Stk.   Pre.Uni. U.Med.  TD % TD % TD % TD % TD % TD % TD %" << endl;
                    cout << Replicate('-', 100) << endl;
                    Articulo a;
                    art.clear();
                    art.seekg(0, ios::beg);
                    while (LeerArt(art, a) && cantRubPos < MAX_ARTICULOS) {
                        short cod = a.CodRubro;
                        if (cod == currentRubro) {
                            cout << setw(8) << right << a.CodArt << " " << left << setw(30) << a.DescripArt << right << setw(4) << a.StockAct
                                << " " << fixed << setprecision(2) << setw(8) << a.PreUni << " " << left << setw(10) << a.UniMed;  // Corregido setw(10)
                            for (int k = 0; k < MAX_PORC_OFERTAS; k++) {
                                cout << " " << setw(1) << a.PorcOfertas[k] << " " << right << setw(2) << a.PorcOfertas[k+1];
                                k++;
                            }
                            cout << endl;
                        }
                    }
                    cout << endl;
                }
            }
        }
    }
    cout << Replicate('=', 100) << endl;
}