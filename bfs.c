#include <stdio.h>
#include <stdlib.h>

#define MAX_ESTADOS 500000
#define MAX_MOVS 4

int movimentos[MAX_MOVS] = {-3, -1, 1, 3};

typedef struct{
    int estado[9];
    int pai;   
    int nivel; 
} Node;

int fila_inicio = 0, fila_fim = 0;
Node fila[MAX_ESTADOS];
int visitados[362880] = {0}; 

void mostra(int vet[9]){
	int i;
    for(i=0; i < 9; i++){
        if(i%3 == 0){
			printf("\n");
		}
        printf("%d ", vet[i]);
    }
    printf("\n");
}

int valida(int pos, int mov){
    int novo = pos + mov;
    if(novo<0 || novo>=9){
		return 0;
	}
    if(mov==-1 && pos%3==0){ 
		return 0;
	}
    if(mov==1 && pos%3==2){ 
		return 0;
	}
    return 1;
}

void copia(int dest[9], int src[9]){
    int i;
    for(i=0; i<9; i++){
        dest[i] = src[i];
	}
}

// Lehmer code
int codifica(int estado[9]){
    int codigo = 0;
    int usado[9] = {0};
	int i,j, menor;
    for(i = 0; i < 9; i++){
        menor = 0;
        for(j=0; j<estado[i]; j++){
            if (!usado[j]){ 
				menor++;
			}
		}
        codigo = codigo * (9 - i) + menor;
        usado[estado[i]] = 1;
    }
    return codigo;
}


void bfs(int inicial[9], int alvo[9], int limite){
    int codigo_ini = codifica(inicial);
    int codigo_alvo = codifica(alvo);

    fila_inicio = fila_fim = 0;
    fila[fila_fim].pai = -1;
    fila[fila_fim].nivel = 0;
    copia(fila[fila_fim].estado, inicial);
    fila_fim++;

    visitados[codigo_ini] = 1;

    int encontrado = -1;

    while(fila_inicio<fila_fim){
        Node atual = fila[fila_inicio];
        fila_inicio++;

        int codigo_atual = codifica(atual.estado);

        if(codigo_atual==codigo_alvo){
            encontrado = fila_inicio - 1;
            break;
        }

        if(atual.nivel >= limite){
            continue;
		}

        int pos_zero;
        for(pos_zero = 0; pos_zero < 9; pos_zero++){
            if(atual.estado[pos_zero] == 0){
                break;
			}
		}
        for(int i=0; i<MAX_MOVS; i++){
            if(!valida(pos_zero, movimentos[i])){
				continue;
			}
            Node novo;
            copia(novo.estado, atual.estado);
            int nova_pos = pos_zero + movimentos[i];

            int tmp = novo.estado[pos_zero];
            novo.estado[pos_zero] = novo.estado[nova_pos];
            novo.estado[nova_pos] = tmp;

            int cod_novo = codifica(novo.estado);

            if(!visitados[cod_novo]){
                visitados[cod_novo] = 1;
                novo.pai = fila_inicio - 1;
                novo.nivel = atual.nivel + 1;
                fila[fila_fim++] = novo;
                if(fila_fim>=MAX_ESTADOS){
                    printf("Limite de memoria atingido!\n");
                    return;
                }
            }
        }
    }

    if(encontrado == -1){
        printf("\nNao foi possivel resolver o puzzle dentro de %d movimentos.\n", limite);
        return;
    }
    int caminho[1000];
    int passos = 0;
    for(int i=encontrado; i!=-1; i=fila[i].pai){
        caminho[passos++] = i;
	}
    printf("\n--- Caminho ate a solucao (%d movimentos) ---\n", passos - 1);
    for(int i=passos - 1; i>=0; i--){
        printf("\nMovimento %d:", passos - 1 - i);
        mostra(fila[caminho[i]].estado);
    }
    printf("\nPuzzle resolvido com sucesso!\n");
}

int main() {
    int inicial[9], alvo[9] = {0,1,2,3,4,5,6,7,8};
    int limite, i;

    printf("Digite a configuracao inicial:\n");
    for(i=0; i<9; i++){ 
        scanf("%d", &inicial[i]);
    }
    printf("Digite o numero maximo de movimentos permitidos: ");
    scanf("%d", &limite);

    bfs(inicial, alvo, limite);

    return 0;
}