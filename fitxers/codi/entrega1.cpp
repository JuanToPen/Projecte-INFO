// El programa muestra un menu que implementa las siguientes funciones:
// - Ver la cantidad de peliculas en la base de datos
// - Imprimir las peliculas por pantalla o guardarlas en un fichero
// - Ver el mayor presupuesto, popularidad o valoracion de las peliculas (o las 3 juntas)
// - Buscar peliculas por un rango de presupuesto, popularidad o valoracion
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct T_Datos
{
    int budget, popularidad, rate;
};

// lectura de ficheros
vector<T_Datos> llegir_fitxer(const string &);
// menus
void menu();
void regresar_menu();
// funciones implementadas
void imprimirPeliculas(vector<T_Datos> &, int &);
void maxim(vector<T_Datos> &, int &);
void rango(int, int, int, vector<T_Datos> &);

int main()
{
    menu();
    return 0;
}

void menu()
{
    vector<T_Datos> datos = llegir_fitxer("fitxers/bases .txt/base2.txt");
    int opcion, op2, op3, op4, n_min, n_max;

    cout << "Bienvenido al menu! Que deseas hacer?" << endl;
    cout << "1. Ver numero de peliculas" << endl;
    cout << "2. Imprimir peliculas" << endl;
    cout << "3. Ver mayor presupuesto, popularidad o valoracion" << endl;
    cout << "4. Buscar por rango de presupuesto, popularidad o valoracion" << endl;
    cout << "5. Salir" << endl;
    cin >> opcion;

    if (opcion == 1)
    {
        cout << "Numero de peliculas en la base de datos: " << datos.size() << endl;
        regresar_menu();
    }
    else if (opcion == 2)
    {
        cout << "Como quieres imprimir las peliculas?" << endl;
        cout << "1. Por pantalla" << endl;
        cout << "2. En un fichero" << endl;
        cin >> op2;
        imprimirPeliculas(datos, op2);
        regresar_menu();
    }
    else if (opcion == 3)
    {
        cout << "Que dato deseas ver?" << endl;
        cout << "1. Presupuesto" << endl;
        cout << "2. Popularidad" << endl;
        cout << "3. Valoracion" << endl;
        cout << "4. Todos" << endl;
        cin >> op3;
        if (op3 == 4)
        {
            maxim(datos, op3 = 1);
            cout << "------------------------" << endl;
            maxim(datos, op3 = 2);
            cout << "------------------------" << endl;
            maxim(datos, op3 = 3);
        }
        else
        {
            maxim(datos, op3);
        }
        regresar_menu();
    }
    else if (opcion == 4)
    {
        cout << "Que dato deseas buscar por rango? (1.Presupuesto, 2.Popularidad, 3.Valoracion): ";
        cin >> op4;
        cout << "Introduce el valor minimo: ";
        cin >> n_min;
        cout << "Introduce el valor maximo: ";
        cin >> n_max;
        rango(op4, n_min, n_max, datos);
        regresar_menu();
    }
    else if (opcion == 5)
    {
        cout << "Gracias por usar la base de datos!" << endl;
    }
    else
    {
        cout << "Opcion no valida" << endl;
        regresar_menu();
    }
    return;
}

vector<T_Datos> llegir_fitxer(const string &t_base2)
{
    vector<T_Datos> datos;
    ifstream Fin(t_base2);
    if (!Fin)
    {
        cout << "Error al abrir el archivo " << t_base2 << endl;
    }

    T_Datos base;
    while (Fin >> base.budget >> base.popularidad >> base.rate)
    {
        datos.push_back(base);
    }

    Fin.close();
    return datos;
}

void imprimirPeliculas(vector<T_Datos> &datos, int &op2)
{
    ofstream Fout("fitxers/peliculas.txt");
    if (op2 == 1)
    {
        cout << "Aqui tienes las peliculas de la base de datos: " << endl;
        for (int i = 0; i < datos.size(); i++)
        {
            cout << i + 1 << "." << endl;
            cout << "Presupuesto: " << datos[i].budget << endl;
            cout << "Popularidad: " << datos[i].popularidad << endl;
            cout << "Valoracion: " << datos[i].rate << endl;
            cout << "------------------------" << endl;
        }
    }
    else if (op2 == 2)
    {
        Fout << "Aqui tienes las peliculas de la base de datos: " << endl;
        for (int i = 0; i < datos.size(); i++)
        {
            Fout << i + 1 << "." << endl;
            Fout << "Presupuesto: " << datos[i].budget << endl;
            Fout << "Popularidad: " << datos[i].popularidad << endl;
            Fout << "Valoracion: " << datos[i].rate << endl;
            Fout << "------------------------" << endl;
        }
        cout << "Peliculas guardadas en: peliculas.txt" << endl;
    }
    else
    {
        cout << "Opcion no valida" << endl;
    }
}

void maxim(vector<T_Datos> &datos, int &op3)
{
    int n_max;
    if (op3 == 1)
    {
        n_max = datos[0].budget;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].budget > n_max)
                n_max = datos[i].budget;
        }
        cout << "El presupuesto mas alto es: " << n_max << endl;
    }
    else if (op3 == 2)
    {
        n_max = datos[0].popularidad;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].popularidad > n_max)
                n_max = datos[i].popularidad;
        }
        cout << "La mayor popularidad es: " << n_max << endl;
    }
    else if (op3 == 3)
    {
        n_max = datos[0].rate;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].rate > n_max)
                n_max = datos[i].rate;
        }
        cout << "La mejor valoracion es: " << n_max << endl;
    }
    else
    {
        cout << "Dato no valido" << endl;
    }
}

void rango(int op4, int n_min, int n_max, vector<T_Datos> &datos)
{
    int cont = 0;
    if (op4 == 1)
    {
        cout << "Peliculas con un presupuesto entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].budget >= n_min && datos[i].budget <= n_max)
            {
                cont++;
                cout << "Pelicula " << cont << "." << endl;
                cout << "Presupuesto: " << datos[i].budget << endl;
                cout << "Valoracion: " << datos[i].rate << endl;
                cout << "Popularidad: " << datos[i].popularidad << endl;
                cout << "------------------------" << endl;
            }
        }
    }
    else if (op4 == 2)
    {
        cout << "Peliculas con una popularidad entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].popularidad >= n_min && datos[i].popularidad <= n_max)
            {
                cont++;
                cout << "Pelicula " << cont << "." << endl;
                cout << "Popularidad: " << datos[i].popularidad << endl;
                cout << "Presupuesto: " << datos[i].budget << endl;
                cout << "Valoracion: " << datos[i].rate << endl;
                cout << "------------------------" << endl;
            }
        }
    }
    else if (op4 == 3)
    {
        cout << "Peliculas con una valoracion entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.size(); i++)
        {
            if (datos[i].rate >= n_min && datos[i].rate <= n_max)
            {
                cont++;
                cout << "Pelicula " << cont << "." << endl;
                cout << "Valoracion: " << datos[i].rate << endl;
                cout << "Presupuesto: " << datos[i].budget << endl;
                cout << "Popularidad: " << datos[i].popularidad << endl;
                cout << "------------------------" << endl;
            }
        }
    }
    else
    {
        cout << "Opcion no valida" << endl;
    }
}

void regresar_menu()
{
    char respuesta;
    cout << "Deseas volver al menu? (s/n): ";
    cin >> respuesta;
    if (respuesta == 's' || respuesta == 'S')
        menu();
    else
        cout << "Gracias por usar la base de datos!" << endl;
}