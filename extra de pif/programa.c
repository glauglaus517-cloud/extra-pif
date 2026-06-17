#include <stdio.h>
#include <stdlib.h>

// Definição da Struct (Atividade 3)
typedef struct {
    int id;
    float preco;
} Produto;

// Função da Atividade 2 e 3: Passagem por referência usando struct e operador seta (->)
void aplicar_desconto(Produto *p, float percentual_desconto) {
    // Modifica o preço original diretamente na memória
    p->preco = p->preco - (p->preco * (percentual_desconto / 100.0));
}

// Função da Atividade 4: Percorrendo o array estritamente com aritmética de ponteiros
void imprimir_produtos(Produto *ptr, int quantidade) {
    printf("\n--- Relatório de Produtos (Estoque) ---\n");
    for (int i = 0; i < quantidade; i++) {
        // (ptr + i) desloca o ponteiro na memória; o operador -> acessa os membros
        printf("Produto ID: %d | Preço Atual: R$ %.2f\n", (ptr + i)->id, (ptr + i)->preco);
    }
    printf("--------------------------------------\n");
}

int main() {
    // --- ATIVIDADE 1: Fundamentos de Ponteiros e Modificação Direta ---
    printf("=== ATIVIDADE 1 ===\n");
    float preco_original = 100.0;
    float *ponteiro_preco = &preco_original;
    
    // Modificação exclusiva através do ponteiro (Aumento de 10%)
    *ponteiro_preco = *ponteiro_preco * 1.10; 
    printf("Preço original modificado via ponteiro (10%% de aumento): R$ %.2f\n\n", preco_original);


    // --- ATIVIDADE 5: Alocação Dinâmica de Memória (malloc e free) ---
    // (Esta seção engloba e expande as dinâmicas das Atividades 2, 3 e 4)
    printf("=== ATIVIDADES 2, 3, 4 e 5 (Sistema de Estoque) ===\n");
    
    int quantidade;
    printf("Quantos produtos deseja cadastrar no estoque? ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0) {
        printf("Quantidade inválida.\n");
        return 1;
    }

    Produto *estoque = (Produto *) malloc(quantidade * sizeof(Produto));
    
    if (estoque == NULL) {
        printf("Erro: Memória insuficiente.\n");
        return 1;
    }

    for (int i = 0; i < quantidade; i++) {
        (estoque + i)->id = i + 1; 
        
        printf("Digite o preço do Produto ID %d: R$ ", (estoque + i)->id);
        if (scanf("%f", &(estoque + i)->preco) != 1) {
            printf("Entrada inválida.\n");
            free(estoque);
            return 1;
        }
    }

    printf("\nEstoque inicial cadastrado:");
    imprimir_produtos(estoque, quantidade);

    // Aplicando desconto (Atividade 2 e 3)
    if (quantidade > 0) {
        float desc = 15.0;
        printf("\nAplicando %.0f%% de desconto no Produto ID 1...\n", desc);
        aplicar_desconto((estoque + 0), desc); 
    }

    // Exibe os produtos após o desconto para comprovar as alterações (Atividade 4)
    printf("\nEstoque após a aplicação do desconto:");
    imprimir_produtos(estoque, quantidade);

    // Liberação da memória alocada (Atividade 5 - Boa prática obrigatória)
    free(estoque);
    estoque = NULL;

    printf("\nMemória desalocada com sucesso. Programa finalizado.\n");
    return 0;
}