import math

# a) Crear clase Ciudad
class Ciudad:
    def __init__(self, nombre, distancia):
        self.nombre = nombre
        self.distancia = distancia

# c) Ordenar ciudades (QuickSort)
def quick_sort(ciudades):
    if len(ciudades) <= 1:
        return ciudades
    else:
        pivote = ciudades[len(ciudades) // 2].distancia
        menores = [c for c in ciudades if c.distancia < pivote]
        iguales = [c for c in ciudades if c.distancia == pivote]
        mayores = [c for c in ciudades if c.distancia > pivote]
        return quick_sort(menores) + iguales + quick_sort(mayores)

# d) Buscar ciudad específica
def buscar_ciudad(ciudades, nombre_buscado):
    for ciudad in ciudades:
        if ciudad.nombre.lower() == nombre_buscado.lower():
            print(f"Ciudad encontrada: {ciudad.nombre} a {ciudad.distancia} km.")
            return ciudad
    print("Ciudad no encontrada.")
    return None

# e) Calcular distancia total recursivamente (Ida y vuelta)
def calcular_distancia_total(ciudades, indice=0):
    # Caso base
    if indice == len(ciudades):
        return 0
    # Llamada recursiva
    return (ciudades[indice].distancia * 2) + calcular_distancia_total(ciudades, indice + 1)

# f) Calcular días requeridos
def calcular_dias(distancia_total, limite_diario):
    return math.ceil(distancia_total / limite_diario)

def main():
    # b) Registrar ciudades
    ciudades = [
        Ciudad("Santiago", 100),
        Ciudad("Puerto Plata", 65),
        Ciudad("La Vega", 90),
        Ciudad("Moca", 50),
        Ciudad("Dajabón", 180)
    ]

    # Ordenar ciudades
    ciudades_ordenadas = quick_sort(ciudades)

    # Imprimir Salida
    print("Orden de entrega:")
    for i, ciudad in enumerate(ciudades_ordenadas, start=1):
        print(f"{i}. {ciudad.nombre} - {ciudad.distancia} km")

    # Calcular e imprimir totales
    total_km = calcular_distancia_total(ciudades_ordenadas)
    print(f"Total ida y vuelta: {total_km} km")

    dias = calcular_dias(total_km, 200)
    print(f"Total de días requeridos: {dias}")

if __name__ == "__main__":
    main()