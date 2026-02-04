import java.util.Scanner;

public class calculadoramatrices {

    static final int FILAS = 2;
    static final int COLUMNAS = 3;

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        int[][] matrizA = new int[FILAS][COLUMNAS];
        int[][] matrizB = new int[FILAS][COLUMNAS];

        System.out.println("Ingresando datos para la Matriz A:\n");
        completarMatrices(matrizA, scanner);
        
        System.out.println("Ingresando datos para la Matriz B:\n");
        completarMatrices(matrizB, scanner);


        int[][] resultadoSuma = sumaMatriz(matrizA, matrizB);
        System.out.println("Resultado de la SUMA\n");
        mostrarResultado(resultadoSuma);


        int[][] resultadoResta = restaMatriz(matrizA, matrizB);
        System.out.println("Resultado de la RESTA\n");
        mostrarResultado(resultadoResta);

        int[][] resultadoMultiplicacion = multiplicacionMatriz(matrizA, matrizB);
        System.out.println("Resultado de la MULTIPLICACIÓN\n");
        mostrarResultado(resultadoMultiplicacion);
        
        scanner.close();
    }

    public static void completarMatrices(int[][] matriz, Scanner scanner) {
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                System.out.print("Ingrese valor para la posición [" + i + "][" + j + "]: ");
                matriz[i][j] = scanner.nextInt();
            }
        }
    }

    public static int[][] sumaMatriz(int[][] a, int[][] b) {
        int[][] resultado = new int[FILAS][COLUMNAS];
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                resultado[i][j] = a[i][j] + b[i][j];
            }
        }
        return resultado;
    }

    public static int[][] restaMatriz(int[][] a, int[][] b) {
        int[][] resultado = new int[FILAS][COLUMNAS];
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                resultado[i][j] = a[i][j] - b[i][j];
            }
        }
        return resultado;
    }

    public static int[][] multiplicacionMatriz(int[][] a, int[][] b) {
        int[][] resultado = new int[FILAS][COLUMNAS];
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {

                resultado[i][j] = a[i][j] * b[i][j];
            }
        }
        return resultado;
    }

    public static void mostrarResultado(int[][] matriz) {
        for (int i = 0; i < FILAS; i++) {
            System.out.print("| ");
            for (int j = 0; j < COLUMNAS; j++) {
                System.out.print(matriz[i][j] + "\t");
            }
            System.out.println("|");
        }
    }
}