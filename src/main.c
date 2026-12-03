#include <stdio.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#define LARGURA_TELA 1280
#define ALTURA_TELA 720
#define FPS 60

// tamanho de cada framer, fundo sala 01
#define FRAME_LARG 128
#define FRAME_ALT 192

// tamanho do personagem na tela
#define DESENHO_LARG 72
#define DESENHO_ALT 108

// fazer o personagem andar, definindo limites no chao
#define LIMITE_ESQ 40
#define LIMITE_DIR 1240
#define LIMITE_CIMA 500
#define LIMITE_CIMA_SALA2 250
#define LIMITE_BAIXO 700

// tamanho do cenario, 6 salas, cada sala tem 1280x720
#define TOTAL_SALAS 6
// define quanto tempo o personagem ficara com o efeito visual de flash vermelho
#define FLASH_DURACAO 20 // frames do flash vermelho (~0,33 s a 60 FPS)
// o efeito visual de flash vermelho vai durar 20 frames -> 20/60 = 0,33 segundos que o personagem ficara com o efeito
// 60 frames = 1 segundo
// 30 frames = 0,5 segundo
// 20 frames = aproximadamente 0,33 segundo
// 10 frames = aproximadamente 0,16 segundo

// ele aciona um contador de framer
// início	20
// 1ª	19
// 2ª	18
// 3ª	17
// 10ª	10
// 19ª	1
// 20ª	0 -> quando chega a zero, o efeito termina.

#define MAX_OBJETOS 14        // quantidade maxima de objetos que o jogador pode interagir na sala 01
#define RAIO_INTERACAO 60     // distancia para poder interagir
#define ACERTOS_NECESSARIOS 3 // quantidade de acertos necessarios para passar de sala

#define ESTADO_JOGANDO 0   // andando
#define ESTADO_LENDO 1     // caixa de texto aberta, personagem parado
#define ESTADO_ESCOLHA 2   // escolhendo uma opcao
#define ESTADO_RESULTADO 3 // resultado da escolha

#define OBJ_CARTAZ 0    // cartaz que o jogador pode interagir e ler
#define OBJ_FRAGMENTO 1 // fragmento que o jogador pode pegar para ganhar pontos

#define ESTADO_PROVA 4     // pergunta final no pulpito
#define ESTADO_CARD 5      // cartao "Voce sabia?"
#define ESTADO_PORTA 6     // som da porta mais tela escurecendo
#define ESTADO_CONCLUIDA 7 // fim da sala 1

#define OBJ_PODIO 2 // pulpito (prova final)

#define TOTAL_OPCOES_PROVA 3
#define OPCAO_CORRETA_PROVA 1 // indice da resposta certa (GABARITO A SEGUNDA E A CORRETA)
#define PORTA_DURACAO 180     // frames da transicao (3 segundos a 60 FPS)
#define ABERTURA_TITULO 95    // duracao do titulo antes de escurecer (~0,75 s)
#define ABERTURA_FADE 30      // duracao de cada fade (~0,3 s)

// define SALA 02

#define ARQ_FUNDO_SALA2 "assets/sala02_fundo.png"
#define ARQ_MAPA_SALA2 "sprites/mapaSala2.png"
#define ARQ_PINOS "sprites/pinos.png"
#define ARQ_PAPEIS "sprites/papeis.png"

// quantidades
#define TOTAL_RELATORIOS 3
#define TOTAL_CIDADES 3
#define INDICE_MESA 3 // serve pra saber ser ele ta interagindo com a mesa ou o papel

// interacao
#define RAIO_RELATORIO 90
#define MESA_X 777 // onde o jogador fica em frente a mesa do mapa
#define MESA_Y 640
#define MESA_RAIO 130

// papeis desenhados
#define PAPEL_LARG 84
#define PAPEL_ALT 54

// mapa desenhado na tela, com os pinos que o jogador deve colocar
#define MAPA_LARG 780
#define MAPA_POS_Y 105
#define PINO_TAM 40 // tamanho do pino desenhado na tela

// pinos
#define BANDEJA_FY 1.10f
#define PINO_VEL_X 0.006f // quanto o pino anda ao segurar a seta
#define PINO_VEL_Y 0.011f
#define TOL_PINO_X 0.05f
#define TOL_PINO_Y 0.08f

//  tempos em frames, 60 = 1 segundo
#define ESPERA_PINOS 90    // tempo mostrando o resultado depois do 3o pino
#define FADE_ENTRADA 45    //  ao entrar na sala 2
#define PORTA2_DURACAO 180 //  para preto ao sair da sala 2

// estado sala 02
#define ESTADO2_JOGANDO 0   // andando
#define ESTADO2_LENDO 1     // caixa de texto aberta
#define ESTADO2_MAPA 2      // mapa aberto, colocando pinos
#define ESTADO2_CARD 3      // cartao "Voce sabia?"
#define ESTADO2_PORTA 4     // tela escurecendo
#define ESTADO2_CONCLUIDA 5 // fim da sala 2

// define SALA 3
#define TOTAL_DOCUMENTOS_SALA3 6

// define SALA 4
#define ARQ_FUNDO_SALA4 "sprites/sala04/sala04_fundo.png"
#define ARQ_MALA "sprites/sala04/mala.png"
#define ARQ_FICHA_CHEGADA "sprites/sala04/ficha_chegada.png"
#define ARQ_FOTOGRAFIA "sprites/sala04/fotografia.png"
#define ARQ_RELAT_TRIAGEM "sprites/sala04/relatorio_triagem.png"
#define ARQ_LISTA_REG "sprites/sala04/lista_registros.png"
#define ARQ_PILHA_PAPEIS "sprites/sala04/pilha_papeis.png"

#define TOTAL_IMG4 6
#define IMG_MALA 0
#define IMG_FICHA 1
#define IMG_FOTO 2
#define IMG_RELAT 3
#define IMG_LISTA 4
#define IMG_PILHA 5
#define TOTAL_OBJ4 5
#define TOTAL_DOC4 5
#define TOTAL_PONTOS4 14
#define MAX_INV4 12
#define TOTAL_PERG4 5
#define TOTAL_OPCOES4 3
#define COLUNAS_INV4 6
#define ESC4 0.766f
#define LIMITE4_ESQ 40
#define LIMITE4_DIR 1240
#define LIMITE4_CIMA 425
#define LIMITE4_BAIXO 700
#define BARREIRA4_X 650
#define RAIO4 55
#define ESPERA4 90
#define ESPERA_ACERTO4 50
#define ESPERA_ERRO4 80
#define FADE4_ENTRADA 45
#define PORTA4_DURACAO 180

#define ESTADO4_JOGANDO 0
#define ESTADO4_MENU 1
#define ESTADO4_LENDO 2
#define ESTADO4_INVENTARIO 3
#define ESTADO4_LOUSA 4
#define ESTADO4_PERGUNTAS 5
#define ESTADO4_CODIGO 6
#define ESTADO4_PORTA 7
#define ESTADO4_CONCLUIDA 8

#define P4_OBJETO 0
#define P4_LOUSA 1
#define P4_DOC 2
#define P4_MESA 3
#define P4_GAVETA 4
#define P4_PORTA 5

// define SALA 5
#define ARQ_FUNDO_SALA5_FABRICA "assets/sala05_fabrica.png"
#define ARQ_FUNDO_SALA5_SUBSOLO "assets/sala05_subsolo.png"
#define ARQ_CAPATAZ5 "sprites/sala05/capataz.png"

#define TOTAL_ESTACOES5 3
#define TOTAL_FRAGMENTOS5 3
#define TOTAL_ESCOMBROS5 4
#define LIMITE5_CIMA 440 // chao da sala 5 comeca aqui
#define RAIO5 70         // distancia para interagir

#define PAINEL5_X 765 // painel de controle da linha
#define PAINEL5_Y 500

#define CAP5_X 1100 // onde o capataz fica
#define CAP5_Y 520
#define CAP5_CICLO 300 // ciclo do capataz = 5 s
#define CAP5_AVISO 180 // a partir daqui aparece o aviso
#define CAP5_OLHAR 240 // a partir daqui ele esta olhando

#define ESC5_VEL 7         // velocidade da queda (pixels por frame)
#define ESC5_RAIO 40       // raio do impacto
#define ESC5_PROTECAO 60   // frames sem levar dano depois de ser atingido
#define POEIRA5_DURACAO 20 // frames da poeira do impacto
#define ALCAPAO5_X 1180
#define ALCAPAO5_Y 650
#define TAD5_X 1030 // Tadeusz
#define TAD5_Y 520

#define MSG5_TEMPO 150 // tempo de uma mensagem na tela
#define DICA5 5400     // 90 s sem progresso: aparece a dica
#define FADE5_ENTRADA 45
#define PORTA5_DURACAO 180

#define ESTADO5_FABRICA 0
#define ESTADO5_LENDO 1
#define ESTADO5_BOMBARDEIO 2
#define ESTADO5_SUBSOLO 3
#define ESTADO5_CIFRA 4
#define ESTADO5_CARD 5
#define ESTADO5_PORTA 6
#define ESTADO5_CONCLUIDA 7
#define ESTADO5_PAINEL 8

// define SALA 6 e cena final

#define ARQ_FUNDO_SALA6 "assets/sala06_fundo.jpg"
#define ARQ_CENA_FINAL_SALA6 "assets/sala06_cena_final.jpg"

#define TOTAL_ESTACOES_SALA6 5
#define TOTAL_PORTOES_SALA6 3

#define ESTADO6_PATIO 0
#define ESTADO6_PAINEL 1
#define ESTADO6_BILHETE 2
#define ESTADO6_CAMINHADA 3
#define ESTADO6_SINTESE 4
#define ESTADO6_CONCLUIDA 5

#define INICIO6_X 90
#define INICIO6_Y 550

#define LIMITE6_ESQ 45
#define LIMITE6_DIR 1235
#define LIMITE6_CIMA 500
#define LIMITE6_BAIXO 690

#define MURAL6_X 184
#define MURAL6_Y 575
#define MURAL6_RAIO 55

#define PORTAO6_CIRCULO_X    890
#define PORTAO6_TRIANGULO_X 1013
#define PORTAO6_QUADRADO_X  1136
#define PORTAO6_Y           575
#define PORTAO6_RAIO         48

#define FINAL6_INICIO_X  300.0f
#define FINAL6_FIM_X 1030.0f
#define FINAL6_Y         590.0f
#define FINAL6_PASSO     2.5f
#define FINAL6_FADE_QUADROS 36
#define FINAL6_TROCA_FRAME 10
#define FINAL6_PAUSA_QUADROS 45
#define FINAL6_TOTAL_CARDS 4

// cria uma variavel global para a pergunta final e as opcoes de resposta, para que o jogador possa interagir com o pulpito e responder a pergunta final
static const char *PERGUNTA_FINAL =
    "Em 1935, as Leis de Nuremberg foram anunciadas. O que elas fizeram?";

static const char *OPCOES_FINAL[TOTAL_OPCOES_PROVA] = {
    "Garantiram os mesmos direitos a todos os alemães.",
    "Tiraram a cidadania dos judeus alemães e criaram regras de exclusão.",
    "Marcaram o início da guerra contra a Polônia."};

static const char *CARD_TEXTO =
    "Em 1935, as Leis de Nuremberg tiraram a cidadania dos judeus alemães. "
    "Um decreto do mesmo ano definiu, por ascendência, quem seria tratado como judeu. "
    "A exclusão virou lei quatro anos antes de a guerra começar.";

// registro de cada jogador
typedef struct
{
    char nome[30];
    int vidas;  // comecs com 3 vidas
    int pontos; // 1 ponto por sala (caso nao perca vida)
    int sala;   // sala (sala 01 agora)
    float x;    // poisocao x e y
    float y;
    float velocidade;
    int direcao; // 0 = frente, 1 = esquerda, 2 = costas, 3 = direita
    int frame;   // 0 = parado, 1 e 2 = passos

    // fazer personagem andar
    int furtivo;
    int contador;

    // efeito visual, contador de frames restantes do flash vermelho
    int flash;
    int alicate;
} Jogador;

// objeto que o jogador pode interagir, ler e pegar pontos
typedef struct
{
    int tipo;         // OBJ_CARTAZ ou OBJ_FRAGMENTO
    float x, y, raio; // ponto de interacao
    int verdadeiro;   // fragmento verdadeiro ou falso
    int resolvido;    // fragmento ja foi resolvido, para nao contar pontos varias vezes
    char titulo[48];
    char texto[320];
    char explicacao[320];
} Objeto;

// cartazes ficam nas paredes, mas o ponto de interacao fica no chao: y=560 ou y=650, dentro da faixa 500 a 700
typedef struct
{
    int estado;
    Objeto objetos[MAX_OBJETOS];
    // o estado e o que impede o personagem de andar enquanto esta lendo um cartaz
    int qtdObjetos;
    int objetoAtivo; // -1 se nenhum, objeto sendo lido
    // objetoAtivo e o indice do cartaz que o jogador esta lendo, para que o texto do cartaz seja exibido na tela
    int tempo; // conta frames, para fechar
    int acertos;
    int vidasPerdidas; // vai servir para a pontuacao final, caso o jogador perca vidas, ele nao ganha pontos
    int opcao;         // 0 = FATO, 1 = PROPAGANDA
    int acertouUltimo;
    int reiniciar;  // 1 se a ultima resposta zerou as vidas
    int tempoPorta; // frames desde que a porta comecou a abrir
} Sala1;

// parei passo 3 Cadastro dos objetos

void iniciarJogador(Jogador *j)
{
    strcpy(j->nome, "Prisioneiro");
    j->vidas = 3;
    j->pontos = 0;
    j->sala = 1;
    j->x = 640;
    j->y = 620;
    j->velocidade = 3.5;
    j->direcao = 0;
    j->frame = 0;

    // personagem andar
    j->furtivo = 0;
    j->contador = 0;

    // efeito visual de flash vermelho
    j->flash = 0;
    j->alicate = 0;
}
// inicia com uma funcao que carrega o ponteiro do jogo e suas vidas, pontos e etc

// desenhando o cenario e personagem
void desenharCenario(ALLEGRO_BITMAP *fundo)
{
    al_draw_scaled_bitmap(fundo,
                          0, 0, al_get_bitmap_width(fundo), al_get_bitmap_height(fundo),
                          0, 0, LARGURA_TELA, ALTURA_TELA, 0);
}

// o recorte e calculado pela linha e coluna
// sx = coluna × FRAME_LARG -> coluna e o frame
// sy = linha × FRAME_ALT -> linha e a direcao do personagem

// ALLEGRO_BITMAP *spritesheet -> imagem do personagem
// Linha Direcao
// 0	frente
// 1	esquerda
// 2	costas

// Se j->direcao for igual a 2, o allegro vai selecionar a linha 2
void desenharJogador(Jogador *j, ALLEGRO_BITMAP *spritesheet)
{
    int linha = j->direcao;
    int flags = 0; // qual transformacao ele deve aplicar na imagem antes de desenha la na tela

    // direita reaproveita a linha da esquerda, vira a imagem para a direita
    if (j->direcao == 3)
    {
        linha = 1;
        flags = ALLEGRO_FLIP_HORIZONTAL;
    }

    int recorteX = j->frame * FRAME_LARG; // qual coluna que sera desenhada
    int recorteY = linha * FRAME_ALT;     // qual linha que sera desenhada

    al_draw_scaled_bitmap(spritesheet,
                          recorteX, recorteY, FRAME_LARG, FRAME_ALT,   // seleciona o recorte da imagem
                          j->x - DESENHO_LARG / 2, j->y - DESENHO_ALT, // destino na tela, basicamente onde sera desenhado
                          DESENHO_LARG, DESENHO_ALT, flags);           // tamanho do personagem na tela e flags para virar a imagem
}

// funcao para fazer o personagem andar
// corrigir conforme o professor falou.
void moverJogador(Jogador *j, ALLEGRO_KEYBOARD_STATE *teclado)
{
    float vel = j->velocidade;
    int andando = 0;
    int trocaFrame = 10;
    int limiteCima = j->sala >= 2 ? LIMITE_CIMA_SALA2 : LIMITE_CIMA;

    // segurando o shift = modo furtivo
    if (al_key_down(teclado, ALLEGRO_KEY_LSHIFT) ||
        al_key_down(teclado, ALLEGRO_KEY_RSHIFT))
    {
        j->furtivo = 1;
        vel = vel / 2;
        trocaFrame = 20;
    }
    else
    {
        j->furtivo = 0;
    }

    if (al_key_down(teclado, ALLEGRO_KEY_LEFT) || al_key_down(teclado, ALLEGRO_KEY_A))
    {
        j->x = j->x - vel;
        j->direcao = 1;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_RIGHT) || al_key_down(teclado, ALLEGRO_KEY_D))
    {
        j->x = j->x + vel;
        j->direcao = 3;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_UP) || al_key_down(teclado, ALLEGRO_KEY_W))
    {
        j->y = j->y - vel;
        j->direcao = 2;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_DOWN) || al_key_down(teclado, ALLEGRO_KEY_S))
    {
        j->y = j->y + vel;
        j->direcao = 0;
        andando = 1;
    }

    // limita a area de movimentacao do personagem para que ele nao saia
    if (j->x < LIMITE_ESQ)
        j->x = LIMITE_ESQ;
    if (j->x > LIMITE_DIR)
        j->x = LIMITE_DIR;
    if (j->y < limiteCima)
        j->y = limiteCima;
    if (j->y > LIMITE_BAIXO)
        j->y = LIMITE_BAIXO;

    // alterando os frames enquanto anda
    if (andando)
    {
        j->contador++;
        if (j->frame == 0)
        {
            j->frame = 1;
        }
        if (j->contador >= trocaFrame)
        {
            j->contador = 0;
            if (j->frame == 1)
            {
                j->frame = 2;
            }
            else
            {
                j->frame = 1;
            }
        }
    }
    else
    {
        j->frame = 0;
        j->contador = 0;
    }
}

// posicao inical da sala -> hub e vidas
void reiniciarSala(Jogador *j)
{
    j->vidas = 3;
    j->x = 640;
    j->y = 620;
    j->direcao = 0;
    j->frame = 0;
    j->contador = 0;
}

// erro ou deteccao custa 1 vida, com flash vermelho
// devolve 1 se as vidas acabaram e a sala foi reiniciada
int perderVida(Jogador *j)
{
    j->vidas--;
    j->flash = FLASH_DURACAO;

    if (j->vidas <= 0)
    {
        reiniciarSala(j);
        return 1;
    }
    return 0; // 0 caso contrario
}

void desenharHUD(Jogador *j, ALLEGRO_FONT *fonte)
{
    int i;

    // cartao de vidas no canto superior esquerdo seperando o header
    al_draw_filled_rounded_rectangle(18, 12, 158, 82, 10, 10,
                                     al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(18, 12, 158, 82, 10, 10,
                              al_map_rgba(210, 190, 150, 150), 1);
    al_draw_text(fonte, al_map_rgb(210, 190, 150), 31, 17, 0, "VIDAS");

    // cheio = vida restantes, apenas contorno -> vida perdida
    for (i = 0; i < 3; i++)
    {
        float cx = 43 + i * 42;
        float cy = 58;
        if (i < j->vidas)
        {
            al_draw_filled_circle(cx, cy, 9, al_map_rgb(185, 42, 35));
        }
        al_draw_circle(cx, cy, 9, al_map_rgb(238, 224, 196), 2);
    }

    // identificador da sala no canto superior direito
    al_draw_filled_rounded_rectangle(1121, 12, 1262, 82, 10, 10,
                                     al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(1121, 12, 1262, 82, 10, 10,
                              al_map_rgba(210, 190, 150, 150), 1);
    al_draw_textf(fonte, al_map_rgb(238, 224, 196),
                  1250, 31, ALLEGRO_ALIGN_RIGHT,
                  "%d/%d", j->sala, TOTAL_SALAS);
}

// header do jogo, com o nome do jogo e a frase de destaque
void desenharIdentidade(ALLEGRO_FONT *fonte_titulo, ALLEGRO_FONT *fonte_descricao)
{
    const char *nome = "SHIFT SPACE RUN";
    const char *destaque = "SPACE";
    const char *prefixo = "SHIFT ";
    const char *frase = "INFILTRE-SE  /  COLETE FRAGMENTOS  /  DESCUBRA A HISTÓRIA";
    int larguraNome = al_get_text_width(fonte_titulo, nome);
    int larguraPrefixo = al_get_text_width(fonte_titulo, prefixo);
    float inicio = (LARGURA_TELA - larguraNome) / 2.0f;

    // reserva uma area propria para o titulo
    al_draw_filled_rounded_rectangle(174, 9, 1106, 96, 12, 12,
                                     al_map_rgba(9, 12, 16, 225));
    al_draw_rounded_rectangle(174, 9, 1106, 96, 12, 12,
                              al_map_rgba(210, 190, 150, 170), 1);

    // logo com sombra e destaque no SPACE
    al_draw_text(fonte_titulo, al_map_rgba(0, 0, 0, 220), inicio + 2, 15, 0, nome);
    al_draw_text(fonte_titulo, al_map_rgb(244, 232, 207), inicio, 13, 0, nome);
    al_draw_text(fonte_titulo, al_map_rgb(190, 45, 37),
                 inicio + larguraPrefixo, 13, 0, destaque);
    al_draw_text(fonte_descricao, al_map_rgb(220, 202, 166),
                 LARGURA_TELA / 2, 62, ALLEGRO_ALIGN_CENTRE, frase);
    al_draw_filled_rectangle(516, 89, 764, 91, al_map_rgb(166, 42, 34));
}

// tela inicial apenas o titulo, seguido de fade
void desenharTelaInicial(ALLEGRO_FONT *fonte_titulo, int quadro)
{
    int alfa = 255;
    int inicioFade = ABERTURA_TITULO;
    int fimFade = ABERTURA_TITULO + ABERTURA_FADE;

    al_clear_to_color(al_map_rgb(0, 0, 0));
    if (quadro >= inicioFade)
    {
        alfa = 255 * (fimFade - quadro) / ABERTURA_FADE;
        if (alfa < 0)
            alfa = 0;
    }
    al_draw_text(fonte_titulo, al_map_rgba(238, 224, 196, alfa),
                 LARGURA_TELA / 2, ALTURA_TELA / 2 - 24,
                 ALLEGRO_ALIGN_CENTER, "Shift Space Run");
}

// flash vermelho por cima de tudo
void desenharFlash(Jogador *j)
{
    if (j->flash > 0)
    {
        // vai diminuindo conforme o flash acaba
        int alfa = (j->flash * 140) / FLASH_DURACAO;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                                 al_map_rgba(180, 0, 0, alfa));
        j->flash--;
    }
}

// sala 01, com cartazes que o jogador pode interagir e ler
void adicionarObjeto(Sala1 *s, int tipo, float x, float y, int verdadeiro,
                     const char *titulo, const char *texto, const char *explicacao)
{
    Objeto *o = &s->objetos[s->qtdObjetos];
    o->tipo = tipo;
    o->x = x;
    o->y = y;
    o->raio = RAIO_INTERACAO;
    o->verdadeiro = verdadeiro;
    o->resolvido = 0;
    strcpy(o->titulo, titulo);
    strcpy(o->texto, texto);
    strcpy(o->explicacao, explicacao);
    s->qtdObjetos++;
}

// adicionando cartazes na sala 01, com posicao x e y e o texto que sera exibido quando o jogador interagir com ele
// trocar lugar de cada objeto
void iniciarSala1(Sala1 *s)
{
    s->estado = ESTADO_JOGANDO;
    s->qtdObjetos = 0;
    s->objetoAtivo = -1;
    s->tempo = 0;
    s->acertos = 0;
    s->vidasPerdidas = 0;
    s->opcao = 0;
    s->acertouUltimo = 0;
    s->reiniciar = 0;
    s->tempoPorta = 0;

    // CARTAZ PARA ELE CONSEGUIR ESTUDAR E PEGAR OS FRAGMENTOS, COM O TEXTO DE PROPAGANDA DO PARTIDO
    adicionarObjeto(s, OBJ_CARTAZ, 140, 560, 0, "Cartaz do partido",
                    "'UM POVO, UM PAÍS, UM LÍDER.' Soa como união. Mas quem decidia quem fazia parte desse 'povo'? Guarde essa pergunta.",
                    "");
    adicionarObjeto(s, OBJ_CARTAZ, 425, 650, 0, "Cartaz do partido",
                    "'ORDEM E PROSPERIDADE PARA TODOS.' Está escrito na parede de um lugar onde ninguém é livre. Slogan não é prova: procure documentos.",
                    "");
    adicionarObjeto(s, OBJ_CARTAZ, 1090, 560, 0, "Cartaz do partido",
                    "'O LÍDER SABE. OUÇA E CONFIE.' Quem escuta uma voz só deixa de comparar. Regra de quem quer sobreviver: desconfie do que não tem data, fonte ou documento.",
                    "");

    // FRAGMENTOS VERDADEIROS (com base nas fontes do USHMM (Museu do Holocausto dos EUA))
    adicionarObjeto(s, OBJ_FRAGMENTO, 235, 650, 1, "Jornal, 30 de janeiro de 1933",
                    "O presidente Hindenburg nomeia Adolf Hitler chanceler. Na última eleição, o partido nazista teve cerca de um terço dos votos, longe da maioria.",
                    "Hitler foi nomeado, não eleito. Chegou ao poder por um acordo entre políticos conservadores, e o partido nunca teve a maioria dos votos.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 520, 560, 1, "Decreto de 13 de março de 1933",
                    "Cria-se o Ministério da Propaganda, entregue a Joseph Goebbels. Rádio, imprensa, cinema e teatro passam a ficar sob a autoridade dele.",
                    "Em poucos meses, o governo passou a decidir o que os alemães liam, ouviam e viam. Controlar a informação foi um dos primeiros passos da ditadura.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 900, 560, 1, "Congresso do Partido, Nuremberg",
                    "Todo ano, o partido tomava Nuremberg com desfiles, bandeiras e discursos encenados para impressionar. Em setembro de 1935, foi nesse palco que Hitler anunciou novas leis.",
                    "Os congressos eram propaganda em forma de espetáculo, feitos para passar força e união. As Leis de Nuremberg foram anunciadas durante o congresso de 1935.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 805, 650, 1, "Lei da Cidadania do Reich, 15/09/1935",
                    "Só é cidadão quem tem 'sangue alemão'. Os judeus deixam de ser cidadãos e viram 'súditos do Estado', sem direitos políticos.",
                    "Centenas de milhares de pessoas que eram alemãs perderam a cidadania e os direitos políticos, quatro anos antes de a guerra começar.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 995, 650, 1, "Decreto de 14 de novembro de 1935",
                    "Em geral, quem tinha três ou quatro avós judeus era considerado judeu pela lei, mesmo sem praticar a religião ou tendo se convertido a outra.",
                    "A lei definiu por descendência: nada que a pessoa acreditasse ou fizesse mudava a classificação. Era perseguição pelo que se é, não pelo que se faz.");

    // FRAGMENTOS FALSOS
    adicionarObjeto(s, OBJ_FRAGMENTO, 330, 560, 0, "Cartaz do partido (sem data)",
                    "'O POVO ALEMÃO ESCOLHEU O SEU LÍDER! Hitler venceu as eleições com a maioria dos votos.'",
                    "Nas eleições de 1932 e 1933 o partido não teve a maioria dos votos, e Hitler assumiu por nomeação. Repare: o cartaz não cita data nem documento.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 700, 650, 0, "Nota oficial (sem fonte)",
                    "A imprensa alemã continua livre. Cada jornal publica o que quiser, sem ordens do governo.",
                    "O Ministério da Propaganda mandava instruções diárias aos jornais sobre o que publicar e o que calar. Jornais de oposição foram fechados.");
    adicionarObjeto(s, OBJ_FRAGMENTO, 710, 560, 0, "Nota oficial (sem fonte)",
                    "As Leis de Nuremberg protegem todos os alemães e garantem os mesmos direitos a cada cidadão.",
                    "A lei fez o contrário: tirou a cidadania dos judeus e proibiu casamentos entre judeus e outros alemães. Propaganda costuma dar nome bonito ao que exclui.");

    // jogador responde a pergunta final no pulpito, com base nos fragmentos que ele leu e pegou, so quando ele tiver 3/3
    adicionarObjeto(s, OBJ_PODIO, 640, 505, 0, "Púlpito",
                    "O púlpito está fechado. Antes de subir, prove que sabe separar fato de propaganda: examine os documentos da sala.",
                    "Releia os documentos. Pista: o que dizia a Lei da Cidadania do Reich, de 1935? E a nota oficial que prometia 'direitos iguais'?");
}
// 300, 560
// 750, 560
// 1200, 560

// devolve o indice do objeto mais perto do jogador, ou -1 se nao tem nenhum -> ver IndiceObjeto.txt
int objetoProximo(Jogador *j, Sala1 *s)
{
    // os objetos ficam num vetor de struct, e objetoProximo percorre esse vetor com um for,
    // verificando a distancia do jogador para cada objeto, e se a distancia for menor que o raio de interacao do objeto,
    // entao o jogador esta perto do objeto e pode interagir com ele
    int i, melhor = -1;
    float menor = 0;
    for (i = 0; i < s->qtdObjetos; i++)
    {
        float dx = j->x - s->objetos[i].x;
        float dy = j->y - s->objetos[i].y;
        float d = dx * dx + dy * dy;
        if (d <= s->objetos[i].raio * s->objetos[i].raio)
        {
            if (melhor == -1 || d < menor)
            {
                melhor = i;
                menor = d;
            }
        }
    }
    return melhor;
}

// confimar escolha para saber de fato se acertou
void confirmarEscolha(Sala1 *s, Jogador *j)
{
    Objeto *o = &s->objetos[s->objetoAtivo];
    int acertou;

    if (s->opcao == 0)
    {
        acertou = o->verdadeiro; // marcou FATO
    }
    else
    {
        acertou = !o->verdadeiro; // marcou PROPAGANDA
    }

    o->resolvido = 1;
    s->acertouUltimo = acertou;

    if (acertou)
    {
        s->acertos++;
    }
    else
    {
        s->vidasPerdidas++;
        s->reiniciar = perderVida(j);
    }
    s->estado = ESTADO_RESULTADO;
}

// setas cima/baixo trocam a alternativa da pergunta final para o jogador escolher, e a funcao mudarOpcaoProva eh chamada a cada aperto de tecla para mudar a opcao selecionada
void mudarOpcaoProva(Sala1 *s, int passo)
{
    if (s->estado != ESTADO_PROVA)
        return;
    s->opcao = s->opcao + passo;
    if (s->opcao < 0)
        s->opcao = TOTAL_OPCOES_PROVA - 1;
    if (s->opcao >= TOTAL_OPCOES_PROVA)
        s->opcao = 0;
}

// confere a resposta da pergunta final
void confirmarProva(Sala1 *s, Jogador *j)
{
    if (s->opcao == OPCAO_CORRETA_PROVA)
    {
        s->estado = ESTADO_CARD;
    }
    else
    {
        s->acertouUltimo = 0;
        s->vidasPerdidas++;
        s->reiniciar = perderVida(j);
        s->estado = ESTADO_RESULTADO; // mostra  ERRADO mais a dica do pulpito
    }
}

// chamada UMA vez a cada aperto da tecla ESPACO, para interagir com o objeto mais proximo do jogador, ou fechar a caixa de texto, ou confirmar a escolha
void interagir(Sala1 *s, Jogador *j)
{
    if (s->estado == ESTADO_JOGANDO)
    {
        int i = objetoProximo(j, s);
        if (i != -1)
        {
            s->objetoAtivo = i;
            // pulpito so abre a prova se o jogador ja fez as 3 provas
            if (s->objetos[i].tipo == OBJ_PODIO && s->acertos >= ACERTOS_NECESSARIOS)
            {
                s->opcao = 0;
                s->estado = ESTADO_PROVA;
            }
            else
            {
                s->estado = ESTADO_LENDO;
            }
        }
    }
    else if (s->estado == ESTADO_LENDO)
    {
        Objeto *o = &s->objetos[s->objetoAtivo];
        if (o->tipo == OBJ_FRAGMENTO && !o->resolvido)
        {
            s->opcao = 0;
            s->estado = ESTADO_ESCOLHA;
        }
        else
        {
            s->estado = ESTADO_JOGANDO;
        }
    }
    else if (s->estado == ESTADO_ESCOLHA)
    {
        confirmarEscolha(s, j);
    }
    else if (s->estado == ESTADO_RESULTADO)
    {
        if (s->reiniciar)
        {
            // guarda as vidas perdidas, errar ate zerar tambem tira o ponto da sala
            int perdidas = s->vidasPerdidas;
            iniciarSala1(s); // vidas zeram e reinicia a sala
            s->vidasPerdidas = perdidas;
        }
        else
        {
            s->estado = ESTADO_JOGANDO;
        }
    }
    else if (s->estado == ESTADO_PROVA)
    {
        confirmarProva(s, j);
    }
    else if (s->estado == ESTADO_CARD)
    {
        // o ponto da sala so conta se nao perdeu nenhuma vida
        if (s->vidasPerdidas == 0)
        {
            j->pontos++;
        }
        s->tempoPorta = 0;
        s->estado = ESTADO_PORTA;
    }
}

// setas esquerda/direita -> quando tiver em opcao de ESCOLHA
void escolherOpcao(Sala1 *s, int opcao)
{
    if (s->estado == ESTADO_ESCOLHA)
    {
        s->opcao = opcao;
    }
}

// funcao de "ESPACO" piscando quando tiver um objeto por perto
void desenharIcone(Jogador *j, Sala1 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado != ESTADO_JOGANDO)
        return;
    if (objetoProximo(j, s) == -1)
        return;

    // pisca para o jogador clicar na tecla ESPACO
    if ((s->tempo / 30) % 2 == 0)
    {
        float x = j->x;
        float y = j->y - DESENHO_ALT - 40;
        al_draw_filled_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(20, 20, 20));
        al_draw_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(230, 230, 230), 2);
        al_draw_text(fonte, al_map_rgb(230, 230, 230), x, y + 4,
                     ALLEGRO_ALIGN_CENTER, "ESPAÇO");
    }
}
// funcao de desenhar caixa de texto do cartaz que o jogador esta lendo, com o texto do cartaz
// painel de leitura, escolha e resultado (fica na parte de baixo da tela)
void desenharPainel(Sala1 *s, ALLEGRO_FONT *fonte)
{
    Objeto *o;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(210, 190, 150);
    ALLEGRO_COLOR cinza = al_map_rgb(150, 145, 135);

    if (s->estado != ESTADO_LENDO && s->estado != ESTADO_ESCOLHA &&
        s->estado != ESTADO_RESULTADO)
        return;
    o = &s->objetos[s->objetoAtivo];

    // mesmo layout do HUD
    al_draw_filled_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12,
                                     al_map_rgba(9, 12, 16, 235));
    al_draw_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12,
                              al_map_rgba(210, 190, 150, 170), 1);
    al_draw_text(fonte, dourado, 105, 467, 0, o->titulo);

    // resultado da escolha, se acertou ou errou, e explicacao do fragmento
    if (s->estado == ESTADO_RESULTADO)
    {
        if (s->acertouUltimo)
        {
            al_draw_text(fonte, al_map_rgb(120, 170, 100), 105, 505, 0, "CORRETO");
        }
        else
        {
            al_draw_text(fonte, al_map_rgb(200, 60, 50), 105, 505, 0, "ERRADO  (-1 vida)");
        }
        al_draw_multiline_text(fonte, bege, 105, 541, LARGURA_TELA - 210, 26, 0,
                               o->explicacao);
        if (s->reiniciar)
        {
            al_draw_text(fonte, al_map_rgb(200, 60, 50), 105, 630, 0,
                         "Suas vidas acabaram. A sala será reiniciada.");
        }
        al_draw_text(fonte, cinza, LARGURA_TELA - 105, 668, ALLEGRO_ALIGN_RIGHT,
                     "[ESPAÇO] continuar");
        return;
    }

    // lendo ou escolhendo, exibe o texto do cartaz ou fragmento
    al_draw_multiline_text(fonte, bege, 105, 505, LARGURA_TELA - 210, 26, 0, o->texto);

    if (s->estado == ESTADO_ESCOLHA)
    {
        // destaca a opcao selecionada
        if (s->opcao == 0)
        {
            al_draw_filled_rounded_rectangle(105, 625, 265, 660, 6, 6,
                                             al_map_rgb(60, 105, 55));
        }
        else
        {
            al_draw_filled_rounded_rectangle(290, 625, 490, 660, 6, 6,
                                             al_map_rgb(135, 38, 32));
        }
        al_draw_text(fonte, bege, 185, 634, ALLEGRO_ALIGN_CENTER, "FATO");
        al_draw_text(fonte, bege, 390, 634, ALLEGRO_ALIGN_CENTER, "PROPAGANDA");
        al_draw_text(fonte, cinza, LARGURA_TELA - 105, 634, ALLEGRO_ALIGN_RIGHT,
                     "SETAS escolhem | [ESPAÇO] confirma");
    }
    else
    {
        if (o->tipo == OBJ_FRAGMENTO && !o->resolvido)
        {
            al_draw_text(fonte, cinza, LARGURA_TELA - 105, 668, ALLEGRO_ALIGN_RIGHT,
                         "[ESPAÇO] analisar este documento");
        }
        else
        {
            al_draw_text(fonte, cinza, LARGURA_TELA - 105, 668, ALLEGRO_ALIGN_RIGHT,
                         "[ESPAÇO] fechar");
        }
    }
}

// cartao de progresso logo abaixo do header PROVAS 1/3
void desenharProgresso(Sala1 *s, ALLEGRO_FONT *fonte)
{
    int a = s->acertos;
    if (a > ACERTOS_NECESSARIOS)
        a = ACERTOS_NECESSARIOS;

    al_draw_filled_rounded_rectangle(540, 104, 740, 136, 8, 8,
                                     al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(540, 104, 740, 136, 8, 8,
                              al_map_rgba(210, 190, 150, 150), 1);
    al_draw_textf(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, 112,
                  ALLEGRO_ALIGN_CENTER, "PROVAS %d/%d", a, ACERTOS_NECESSARIOS);
}

// pergunta final no pulpito, com 3 alternativas
void desenharProvaFinal(Sala1 *s, ALLEGRO_FONT *fonte)
{
    int i;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(210, 190, 150);
    ALLEGRO_COLOR cinza = al_map_rgb(150, 145, 135);

    if (s->estado != ESTADO_PROVA)
        return;

    al_draw_filled_rounded_rectangle(80, 400, LARGURA_TELA - 80, 695, 12, 12,
                                     al_map_rgba(9, 12, 16, 240));
    al_draw_rounded_rectangle(80, 400, LARGURA_TELA - 80, 695, 12, 12,
                              al_map_rgba(210, 190, 150, 170), 1);
    al_draw_text(fonte, dourado, 105, 417, 0, "PROVA FINAL");
    al_draw_multiline_text(fonte, bege, 105, 455, LARGURA_TELA - 210, 26, 0,
                           PERGUNTA_FINAL);

    for (i = 0; i < TOTAL_OPCOES_PROVA; i++)
    {
        float y = 530 + i * 42;
        if (i == s->opcao)
        {
            al_draw_filled_rounded_rectangle(105, y - 6, LARGURA_TELA - 105, y + 30, 6, 6,
                                             al_map_rgb(70, 58, 38));
            al_draw_rounded_rectangle(105, y - 6, LARGURA_TELA - 105, y + 30, 6, 6,
                                      dourado, 1);
        }
        al_draw_textf(fonte, bege, 125, y + 2, 0, "%c)  %s", 'A' + i, OPCOES_FINAL[i]);
    }
    al_draw_text(fonte, cinza, LARGURA_TELA - 105, 668, ALLEGRO_ALIGN_RIGHT,
                 "SETAS cima/baixo escolhem | [ESPAÇO] confirma");
}

// cartao Voce sabia?, so aparece depois de acertar a prova final
void desenharCard(Sala1 *s, ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonte_titulo)
{
    if (s->estado != ESTADO_CARD)
        return;

    // escurece a sala por tras do cartao
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 170));

    al_draw_filled_rounded_rectangle(250, 170, 1030, 530, 14, 14,
                                     al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(250, 170, 1030, 530, 14, 14,
                              al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte_titulo, al_map_rgb(190, 45, 37), LARGURA_TELA / 2, 195,
                 ALLEGRO_ALIGN_CENTER, "VOCÊ SABIA?");
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, 280,
                           680, 28, ALLEGRO_ALIGN_CENTER, CARD_TEXTO);
    al_draw_text(fonte, al_map_rgb(150, 145, 135), LARGURA_TELA / 2, 480,
                 ALLEGRO_ALIGN_CENTER, "[ESPAÇO] abrir a porta");
}

// escurece a tela durante a porta e mostra uma previa da sala 2
void desenharTransicao(Sala1 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado == ESTADO_PORTA)
    {
        int alfa = (s->tempoPorta * 255) / PORTA_DURACAO;
        if (alfa > 255)
            alfa = 255;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO_CONCLUIDA)
    {
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgb(0, 0, 0));
        al_draw_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, ALTURA_TELA / 2,
                     ALLEGRO_ALIGN_CENTER, "SALA 2 - em construção");
    }
}

// para a musica
ALLEGRO_AUDIO_STREAM *trocarMusica(ALLEGRO_AUDIO_STREAM *atual, const char *arquivo)
{
    ALLEGRO_AUDIO_STREAM *nova;

    if (atual != NULL)
    {
        al_destroy_audio_stream(atual);
    }
    nova = al_load_audio_stream(arquivo, 4, 2048);
    if (nova == NULL)
    {
        fprintf(stderr, "aviso: nao carregou %s\n", arquivo);
        return NULL;
    }
    al_attach_audio_stream_to_mixer(nova, al_get_default_mixer());
    al_set_audio_stream_playmode(nova, ALLEGRO_PLAYMODE_LOOP);
    al_set_audio_stream_gain(nova, 0.6);
    return nova;
}

// SALA 2

// um relatorio (papel) em cima do balcao
typedef struct
{
    float x, y;               // onde o jogador fica para poder ler
    float desenhoX, desenhoY; // onde o papel aparece desenhado no cenario centro do papel
    int lido;
    char titulo[48];
    char texto[320];
} Relatorio;

// uma cidade marcavel no mapa
typedef struct
{
    const char *nome;
    float fx, fy;
} Cidade;

static const Cidade CIDADES[TOTAL_CIDADES] = {
    {"Londres", 0.275f, 0.427f},
    {"Roterdã", 0.366f, 0.420f},
    {"Varsóvia", 0.635f, 0.451f}};

// indica a ordem certa dos pinos no mapa
static const int ORDEM_CORRETA[TOTAL_CIDADES] = {2, 1, 0};

static const char *CARD_TEXTO_SALA2 =
    "A invasão da Polônia, em 1º de setembro de 1939, marca o início da Segunda Guerra Mundial na Europa. "
    "Com o avanço rápido e os bombardeios em cidades como Varsóvia, Roterdã e Londres, o conflito deixou de "
    "atingir apenas frentes militares e passou a castigar áreas urbanas e civis, mostrando a lógica da guerra total.";

static const char *AVISO_MESA =
    "Esta é a mesa de comando, com o mapa da Europa. Antes de marcar os ataques, leia os 3 relatórios "
    "em cima do balcão, ao lado da mesa. Procure os papéis com brilho azul.";

typedef struct
{
    int estado;
    Relatorio relatorios[TOTAL_RELATORIOS];
    int relatorioAtivo;          // 0, 1, 2 = relatorio / INDICE_MESA = aviso da mesa
    int lidos;                   // quantos relatorios diferentes ja foram lidos
    float movFx, movFy;          // posicao (0.0 a 1.0 no mapa) do pino que o jogador esta movendo
    float pinoFx[TOTAL_CIDADES]; // posicao dos pinos que ja foram colocados no mapa
    float pinoFy[TOTAL_CIDADES];
    int qtdPinos; // quantos pinos ja estao no mapa
    int espera;   // contador de frames mostrando o resultado
    int acertou;  // resultado da ultima conferencia
    int tempo;    // conta frames (para piscar e fade)
    int tempoPorta;
} Sala2;

// guarda um relatorio no vetor, na posicao i
void adicionarRelatorio(Sala2 *s, int i, float x, float y, float desenhoX, float desenhoY,
                        const char *titulo, const char *texto)
{
    Relatorio *r = &s->relatorios[i];
    r->x = x;
    r->y = y;
    r->desenhoX = desenhoX;
    r->desenhoY = desenhoY;
    r->lido = 0;
    strcpy(r->titulo, titulo);
    strcpy(r->texto, texto);
}

// posicao (de 0.0 a 1.0) do lugar do pino numero i na bandeja embaixo do mapa
float bandejaFx(int i)
{
    return 0.385f + i * 0.115f;
}

// o proximo pino volta para o lugar dele na bandeja, pronto para ser movido
void pegarProximoPino(Sala2 *s)
{
    s->movFx = bandejaFx(s->qtdPinos);
    s->movFy = BANDEJA_FY;
}

void iniciarSala2(Sala2 *s)
{
    int i;
    s->estado = ESTADO2_JOGANDO;
    s->relatorioAtivo = -1;
    s->lidos = 0;
    s->qtdPinos = 0;
    s->espera = 0;
    s->acertou = 0;
    s->tempo = 0;
    s->tempoPorta = 0;
    for (i = 0; i < TOTAL_CIDADES; i++)
    {
        s->pinoFx[i] = 0;
        s->pinoFy[i] = 0;
    }
    pegarProximoPino(s);
    // os 2 primeiros numeros: onde o jogador fica para ler (no chao, perto do balcao)
    // os 2 ultimos numeros: onde o papel aparece desenhado em cima do balcao
    adicionarRelatorio(s, 0, 215, 570, 115, 478, "Relatório 1 - 1º de setembro de 1939",
                       "1º de setembro de 1939: ataques rápidos e coordenados dão início à guerra na Europa com a invasão da Polônia. "
                       "Em seguida, bombardeios atingem Varsóvia, mostrando o avanço acelerado desse novo estilo de guerra.");
    adicionarRelatorio(s, 1, 270, 505, 170, 418, "Relatório 2 - Maio de 1940",
                       "Maio de 1940: o avanço segue para o oeste da Europa. Bombardeios intensos atingem Roterdã, "
                       "deixando claro que áreas urbanas e civis estavam dentro da rota do conflito.");
    adicionarRelatorio(s, 2, 330, 430, 235, 358, "Relatório 3 - 1940 a 1941 (a Blitz)",
                       "1940-1941: na campanha aérea conhecida como Blitz, bombardeios repetidos castigam Londres por meses. "
                       "A guerra se estende contra a população civil, marcando o avanço da chamada \"guerra total\".");
}

// devolve 0, 1 ou 2 (relatorio mais perto), INDICE_MESA (3) se estiver perto da mesa, ou -1 se nao tem nada perto
int objetoProximoSala2(Jogador *j, Sala2 *s)
{
    int i, melhor = -1;
    float menor = 0;
    float dx, dy, d;

    for (i = 0; i < TOTAL_RELATORIOS; i++)
    {
        dx = j->x - s->relatorios[i].x;
        dy = j->y - s->relatorios[i].y;
        d = dx * dx + dy * dy;
        if (d <= RAIO_RELATORIO * RAIO_RELATORIO)
        {
            if (melhor == -1 || d < menor)
            {
                melhor = i;
                menor = d;
            }
        }
    }

    // a mesa so ganha se nenhum relatorio estiver mais perto
    dx = j->x - MESA_X;
    dy = j->y - MESA_Y;
    d = dx * dx + dy * dy;
    if (d <= MESA_RAIO * MESA_RAIO)
    {
        if (melhor == -1 || d < menor)
        {
            melhor = INDICE_MESA;
        }
    }
    return melhor;
}

// chamada UMA vez a cada aperto de ESPACO fora do mapa
void interagirSala2(Sala2 *s, Jogador *j)
{
    if (s->estado == ESTADO2_JOGANDO)
    {
        int i = objetoProximoSala2(j, s);
        if (i == -1)
            return;

        if (i == INDICE_MESA)
        {
            // chegou perto da mesa e apertou ESPACO: abre o mapa na tela
            pegarProximoPino(s); // o pino volta para a bandeja
            s->estado = ESTADO2_MAPA;
        }
        else
        {
            s->relatorioAtivo = i;
            if (!s->relatorios[i].lido)
            {
                s->relatorios[i].lido = 1;
                s->lidos++;
            }
            s->estado = ESTADO2_LENDO;
        }
    }
    else if (s->estado == ESTADO2_LENDO)
    {
        s->estado = ESTADO2_JOGANDO;
    }
    else if (s->estado == ESTADO2_CARD)
    {
        // sem punicao de vida na sala 2, entao o ponto da sala sempre conta
        j->pontos++;
        s->tempoPorta = 0;
        s->estado = ESTADO2_PORTA;
    }
}

// as setas movem o pino pelo mapa (chamada a cada tick, enquanto a seta esta apertada)
void moverPino(Sala2 *s, ALLEGRO_KEYBOARD_STATE *teclado)
{
    if (s->estado != ESTADO2_MAPA || s->espera > 0)
        return;
    if (s->qtdPinos >= TOTAL_CIDADES)
        return;

    if (al_key_down(teclado, ALLEGRO_KEY_LEFT) || al_key_down(teclado, ALLEGRO_KEY_A))
    {
        s->movFx = s->movFx - PINO_VEL_X;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_RIGHT) || al_key_down(teclado, ALLEGRO_KEY_D))
    {
        s->movFx = s->movFx + PINO_VEL_X;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_UP) || al_key_down(teclado, ALLEGRO_KEY_W))
    {
        s->movFy = s->movFy - PINO_VEL_Y;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_DOWN) || al_key_down(teclado, ALLEGRO_KEY_S))
    {
        s->movFy = s->movFy + PINO_VEL_Y;
    }

    // o pino nao sai da area do mapa + bandeja
    if (s->movFx < 0.0f)
        s->movFx = 0.0f;
    if (s->movFx > 1.0f)
        s->movFx = 1.0f;
    if (s->movFy < 0.0f)
        s->movFy = 0.0f;
    if (s->movFy > BANDEJA_FY + 0.04f)
        s->movFy = BANDEJA_FY + 0.04f;
}

// ESPACO dentro do mapa: gruda o pino (1, 2 ou 3) no lugar onde ele esta
void colocarPino(Sala2 *s, Jogador *j)
{
    int i;
    if (s->estado != ESTADO2_MAPA || s->espera > 0)
        return;
    if (s->qtdPinos >= TOTAL_CIDADES)
        return;

    // se o pino ainda esta na bandeja (abaixo do mapa), nao da para grudar
    if (s->movFy > 1.0f)
        return;

    s->pinoFx[s->qtdPinos] = s->movFx;
    s->pinoFy[s->qtdPinos] = s->movFy;
    s->qtdPinos++;

    if (s->qtdPinos < TOTAL_CIDADES)
    {
        pegarProximoPino(s); // o proximo pino aparece na bandeja
    }
    else
    {
        // colocou o terceiro: confere se cada pino esta perto da cidade certa
        s->acertou = 1;
        for (i = 0; i < TOTAL_CIDADES; i++)
        {
            int c = ORDEM_CORRETA[i];
            float dx = s->pinoFx[i] - CIDADES[c].fx;
            float dy = s->pinoFy[i] - CIDADES[c].fy;
            if (dx < 0)
                dx = -dx;
            if (dy < 0)
                dy = -dy;
            if (dx > TOL_PINO_X || dy > TOL_PINO_Y)
            {
                s->acertou = 0;
            }
        }

        s->espera = ESPERA_PINOS; // mostra o resultado por um tempo

        if (!s->acertou)
        {
            int salaReiniciada = perderVida(j);

            if (salaReiniciada)
            {
                iniciarSala2(s);
                j->x = 640;
                j->y = 690;
                j->direcao = 0;
                j->frame = 0;
                s->estado = ESTADO2_JOGANDO;
            }
        }
    }
}

// BACKSPACE: tira o ultimo pino colocado
void tirarPino(Sala2 *s)
{
    if (s->estado != ESTADO2_MAPA || s->espera > 0)
        return;
    if (s->qtdPinos > 0)
    {
        s->qtdPinos--;
        pegarProximoPino(s);
    }
}

// recebe cada tecla apertada (KEY_DOWN) enquanto estiver na sala 2
void teclasSala2(Sala2 *s, Jogador *j, int tecla)
{
    if (tecla == ALLEGRO_KEY_SPACE)
    {
        if (s->estado == ESTADO2_MAPA)
        {
            colocarPino(s, j);
        }
        else
        {
            interagirSala2(s, j);
        }
    }
    if (s->estado == ESTADO2_MAPA)
    {
        if (tecla == ALLEGRO_KEY_BACKSPACE)
        {
            tirarPino(s);
        }
        if (tecla == ALLEGRO_KEY_Q && s->espera == 0)
        {
            s->estado = ESTADO2_JOGANDO; // fecha o mapa sem perder os pinos
        }
    }
}

// chamada UMA vez por tick do timer (60 vezes por segundo)
void atualizarSala2(Sala2 *s)
{
    s->tempo++;

    // contagem do resultado dos pinos
    if (s->espera > 0)
    {
        s->espera--;
        if (s->espera == 0)
        {
            if (s->acertou)
            {
                s->estado = ESTADO2_CARD; // acertou: cartao "Voce sabia?"
            }
            else
            {
                s->qtdPinos = 0; // errou: pinos voltam para a bandeja
                pegarProximoPino(s);
            }
        }
    }

    // transicao de saida
    if (s->estado == ESTADO2_PORTA)
    {
        s->tempoPorta++;
        if (s->tempoPorta >= PORTA2_DURACAO)
        {
            s->estado = ESTADO2_CONCLUIDA;
            // quando a sala 3 existir, e aqui que se troca para ela (jogador.sala = 3)
        }
    }
}

// desenho da sala 2, com o jogador, os relatorios e a mesa

// os 3 papeis em cima do balcao, usando o sprite papeis.png
// depois de lido, o papel fica cinza (mas pode ser lido de novo)
void desenharRelatorios(Sala2 *s, ALLEGRO_BITMAP *papeis)
{
    int i;

    for (i = 0; i < TOTAL_RELATORIOS; i++)
    {
        Relatorio *r = &s->relatorios[i];
        ALLEGRO_COLOR cor = al_map_rgb(255, 255, 255); // branco = desenha sem mudar a cor

        if (r->lido)
        {
            cor = al_map_rgb(120, 120, 120);
        }

        // recorta a celula do papel i e desenha no tamanho real, centralizado no ponto do papel
        al_draw_tinted_bitmap_region(papeis, cor,
                                     i * PAPEL_LARG, 0, PAPEL_LARG, PAPEL_ALT,
                                     r->desenhoX - PAPEL_LARG / 2, r->desenhoY - PAPEL_ALT / 2, 0);
    }
}

// quando os 3 relatorios foram lidos, a mesa do mapa pisca em azul para chamar o jogador
void desenharDicaMesa(Sala2 *s)
{
    if (s->estado != ESTADO2_JOGANDO || s->lidos < TOTAL_RELATORIOS)
        return;
    if ((s->tempo / 30) % 2 == 0)
    {
        al_draw_rectangle(555, 279, 999, 532, al_map_rgb(110, 190, 255), 3);
    }
}

// "ESPACO" piscando perto de um papel ou da mesa
void desenharIconeSala2(Jogador *j, Sala2 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado != ESTADO2_JOGANDO)
        return;
    if (objetoProximoSala2(j, s) == -1)
        return;

    if ((s->tempo / 30) % 2 == 0)
    {
        float x = j->x;
        float y = j->y - DESENHO_ALT - 40;
        al_draw_filled_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(20, 20, 20));
        al_draw_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(230, 230, 230), 2);
        al_draw_text(fonte, al_map_rgb(230, 230, 230), x, y + 4,
                     ALLEGRO_ALIGN_CENTER, "ESPAÇO");
    }
}

// cartao RELATORIOS 1/3 logo abaixo do header
void desenharProgressoSala2(Sala2 *s, ALLEGRO_FONT *fonte)
{
    al_draw_filled_rounded_rectangle(520, 104, 760, 136, 8, 8,
                                     al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(520, 104, 760, 136, 8, 8,
                              al_map_rgba(210, 190, 150, 150), 1);
    al_draw_textf(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, 112,
                  ALLEGRO_ALIGN_CENTER, "RELATÓRIOS %d/%d", s->lidos, TOTAL_RELATORIOS);
}

// caixa de leitura na parte de baixo (mesmo layout da sala 1)
void desenharPainelSala2(Sala2 *s, ALLEGRO_FONT *fonte)
{
    const char *titulo;
    const char *texto;

    if (s->estado != ESTADO2_LENDO)
        return;

    if (s->relatorioAtivo == INDICE_MESA)
    {
        titulo = "Mesa de comando";
        texto = AVISO_MESA;
    }
    else
    {
        titulo = s->relatorios[s->relatorioAtivo].titulo;
        texto = s->relatorios[s->relatorioAtivo].texto;
    }

    al_draw_filled_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12,
                                     al_map_rgba(9, 12, 16, 235));
    al_draw_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12,
                              al_map_rgba(210, 190, 150, 170), 1);
    al_draw_text(fonte, al_map_rgb(210, 190, 150), 105, 467, 0, titulo);
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), 105, 505,
                           LARGURA_TELA - 210, 26, 0, texto);
    al_draw_text(fonte, al_map_rgb(150, 145, 135), LARGURA_TELA - 105, 668,
                 ALLEGRO_ALIGN_RIGHT, "[ESPAÇO] fechar");
}

// o mapa grande no meio da tela, com a bandeja de pinos embaixo
void desenharMapa(Sala2 *s, ALLEGRO_BITMAP *mapa, ALLEGRO_BITMAP *pinos, ALLEGRO_FONT *fonte)
{
    int i;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(240, 210, 120);
    ALLEGRO_COLOR cinza = al_map_rgb(150, 145, 135);

    // tamanho do mapa na tela: largura fixa e altura proporcional
    float larg = MAPA_LARG;
    float alt = al_get_bitmap_height(mapa) * (larg / al_get_bitmap_width(mapa));
    float mx = (LARGURA_TELA - larg) / 2; // centralizado na horizontal
    float my = MAPA_POS_Y;
    float yBandeja = my + BANDEJA_FY * alt; // altura (na tela) onde ficam os pinos que sobram

    // o arquivo pinos.png tem 3 pinos lado a lado: cada um ocupa 1/3 da largura
    int pinoLarg = al_get_bitmap_width(pinos) / TOTAL_CIDADES;
    int pinoAlt = al_get_bitmap_height(pinos);

    if (s->estado != ESTADO2_MAPA)
        return;

    // escurece a sala por tras do mapa
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 190));

    // o mapa
    al_draw_scaled_bitmap(mapa,
                          0, 0, al_get_bitmap_width(mapa), al_get_bitmap_height(mapa),
                          mx, my, larg, alt, 0);

    // bandeja embaixo do mapa, onde ficam os pinos que ainda nao foram usados
    al_draw_filled_rounded_rectangle(mx + 0.30f * larg, yBandeja - 32,
                                     mx + 0.70f * larg, yBandeja + 32, 10, 10, al_map_rgba(9, 12, 16, 235));
    al_draw_rounded_rectangle(mx + 0.30f * larg, yBandeja - 32,
                              mx + 0.70f * larg, yBandeja + 32, 10, 10, al_map_rgba(210, 190, 150, 170), 1);

    // pinos que ainda faltam: o primeiro da fila e o que o jogador esta movendo
    for (i = s->qtdPinos; i < TOTAL_CIDADES; i++)
    {
        float fx = bandejaFx(i);
        float fy = BANDEJA_FY;
        float px, py;

        if (i == s->qtdPinos)
        {
            fx = s->movFx;
            fy = s->movFy;
        }
        px = mx + fx * larg;
        py = my + fy * alt;

        al_draw_scaled_bitmap(pinos,
                              i * pinoLarg, 0, pinoLarg, pinoAlt,
                              px - PINO_TAM / 2, py - PINO_TAM / 2, PINO_TAM, PINO_TAM, 0);

        // anel dourado piscando no pino que esta sendo movido
        if (i == s->qtdPinos && s->espera == 0)
        {
            float raio = PINO_TAM / 2 + 4 + ((s->tempo / 15) % 2) * 3;
            al_draw_circle(px, py, raio, dourado, 2);
        }
    }

    // pinos ja colocados: o numero do pino e a posicao dele no vetor (0 -> pino 1)
    for (i = 0; i < s->qtdPinos; i++)
    {
        float px = mx + s->pinoFx[i] * larg;
        float py = my + s->pinoFy[i] * alt;
        al_draw_scaled_bitmap(pinos,
                              i * pinoLarg, 0, pinoLarg, pinoAlt,
                              px - PINO_TAM / 2, py - PINO_TAM / 2, PINO_TAM, PINO_TAM, 0);
    }

    // textos abaixo do mapa
    if (s->espera > 0)
    {
        if (s->acertou)
        {
            al_draw_text(fonte, al_map_rgb(120, 170, 100), LARGURA_TELA / 2, 640,
                         ALLEGRO_ALIGN_CENTER, "ORDEM CORRETA!");
        }
        else
        {
            al_draw_text(fonte, al_map_rgb(200, 60, 50), LARGURA_TELA / 2, 640,
                         ALLEGRO_ALIGN_CENTER, "ORDEM ERRADA. Os pinos voltam ao início, tente de novo (sem perder vida).");
        }
    }
    else
    {
        al_draw_textf(fonte, bege, LARGURA_TELA / 2, 626, ALLEGRO_ALIGN_CENTER,
                      "Pino %d de %d: leve até a cidade do ataque", s->qtdPinos + 1, TOTAL_CIDADES);
        al_draw_text(fonte, cinza, LARGURA_TELA / 2, 656, ALLEGRO_ALIGN_CENTER,
                     "SETAS movem o pino | [ESPAÇO] gruda o pino no mapa");
        al_draw_text(fonte, cinza, LARGURA_TELA / 2, 684, ALLEGRO_ALIGN_CENTER,
                     "[BACKSPACE] tira o último pino | [Q] fecha o mapa");
    }
}

// cartao "Voce sabia?" da sala 2
void desenharCardSala2(Sala2 *s, ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonte_titulo)
{
    if (s->estado != ESTADO2_CARD)
        return;

    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 170));

    al_draw_filled_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                                     al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                              al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte_titulo, al_map_rgb(190, 45, 37), LARGURA_TELA / 2, 195,
                 ALLEGRO_ALIGN_CENTER, "VOCÊ SABIA?");
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, 270,
                           680, 28, ALLEGRO_ALIGN_CENTER, CARD_TEXTO_SALA2);
    al_draw_text(fonte, al_map_rgb(150, 145, 135), LARGURA_TELA / 2, 495,
                 ALLEGRO_ALIGN_CENTER, "[ESPAÇO] continuar");
}

// fade-in ao entrar, fade-out ao sair e tela final da sala 2
void desenharTransicaoSala2(Sala2 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado == ESTADO2_JOGANDO && s->tempo < FADE_ENTRADA)
    {
        int alfa = 255 - (s->tempo * 255) / FADE_ENTRADA;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO2_PORTA)
    {
        int alfa = (s->tempoPorta * 255) / PORTA2_DURACAO;
        if (alfa > 255)
            alfa = 255;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO2_CONCLUIDA)
    {
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgb(0, 0, 0));
        al_draw_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, ALTURA_TELA / 2,
                     ALLEGRO_ALIGN_CENTER, "SALA 3 - em construção");
    }
}

// junta tudo da sala 2 na ordem certa (o que vem depois aparece por cima)
void desenharSala2(Sala2 *s, Jogador *j,
                   ALLEGRO_BITMAP *fundo, ALLEGRO_BITMAP *spritesheet,
                   ALLEGRO_BITMAP *mapa, ALLEGRO_BITMAP *pinos, ALLEGRO_BITMAP *papeis,
                   ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonte_titulo, ALLEGRO_FONT *fonte_descricao)
{
    desenharCenario(fundo);
    desenharDicaMesa(s);
    desenharRelatorios(s, papeis);
    desenharJogador(j, spritesheet);
    desenharIconeSala2(j, s, fonte);
    desenharHUD(j, fonte);
    desenharProgressoSala2(s, fonte);
    desenharPainelSala2(s, fonte);
    desenharIdentidade(fonte_titulo, fonte_descricao);
    desenharFlash(j);
    desenharMapa(s, mapa, pinos, fonte);
    desenharCardSala2(s, fonte, fonte_titulo);
    desenharTransicaoSala2(s, fonte);
}

// fim da sala 2: o jogador ja leu os 3 relatorios, colocou os pinos no mapa e abriu a porta

// SALA 3
typedef struct
{
    float x;
    float y;
    int coletado;
    ALLEGRO_BITMAP *imagemChao;
} DocumentoSala3;

typedef struct
{
    int aberto;
    int cardAberto;
    int leitura;
    int selecionado;
    int molduraSelecionada;
    int preenchidos;
    int ordem[TOTAL_DOCUMENTOS_SALA3];
    int erro;
    ALLEGRO_BITMAP *miniaturas[TOTAL_DOCUMENTOS_SALA3];
} MuralSala3;

int carregarDocumentosSala3(DocumentoSala3 documentos[])
{
    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        char caminho[64];

        snprintf(caminho, sizeof caminho,
                 "sprites/sala03/documento_%02d_chao.png", i + 1);

        documentos[i].imagemChao = al_load_bitmap(caminho);

        if (documentos[i].imagemChao == NULL)
        {
            fprintf(stderr, "Erro ao carregar %s\n", caminho);
            return 0;
        }
    }

    return 1;
}

int carregarMiniaturasSala3(MuralSala3 *mural)
{
    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        char caminho[64];

        snprintf(caminho, sizeof caminho,
                 "sprites/sala03/documento_%02d_mural.png", i + 1);

        mural->miniaturas[i] = al_load_bitmap(caminho);

        if (mural->miniaturas[i] == NULL)
        {
            fprintf(stderr, "Erro ao carregar %s\n", caminho);
            return 0;
        }
    }

    return 1;
}

int coletarDocumentoSala3(DocumentoSala3 documentos[], const Jogador *jogador)
{
    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        float dx = jogador->x - documentos[i].x;
        float dy = jogador->y - documentos[i].y;

        if (!documentos[i].coletado && dx * dx + dy * dy <= 40 * 40)
        {
            documentos[i].coletado = 1;
            return i;
        }
    }

    return -1;
}

// define a ordem correta dos documentos no mural e verifica se o jogador acertou

void teclasSala3(DocumentoSala3 documentos[], MuralSala3 *mural,
                 Jogador *jogador, int tecla)
{
    // numeros dos arquivos, na ordem esperada no mural.
    const int ordemCorreta[TOTAL_DOCUMENTOS_SALA3] = {1, 2, 3, 4, 5, 6};

    if (mural->cardAberto)
    {
        if (tecla == ALLEGRO_KEY_SPACE)
        {
            mural->cardAberto = 0;
            mural->aberto = 0;
            jogador->sala = 4;
        }
        return;
    }

    if (mural->leitura >= 0)
    {
        if (tecla == ALLEGRO_KEY_SPACE)
        {
            mural->leitura = -1;
        }
        return;
    }

    if (!mural->aberto)
    {
        if (tecla != ALLEGRO_KEY_SPACE)
        {
            return;
        }

        mural->leitura = coletarDocumentoSala3(documentos, jogador);
        if (mural->leitura >= 0)
        {
            return;
        }

        if (jogador->x < 540 || jogador->x > 755 || jogador->y > 480)
        {
            return;
        }

        for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
        {
            if (!documentos[i].coletado)
            {
                return;
            }
        }

        mural->aberto = 1;
        return;
    }

    if (tecla >= ALLEGRO_KEY_1 && tecla <= ALLEGRO_KEY_6)
    {
        mural->selecionado = tecla - ALLEGRO_KEY_1;
        return;
    }

    switch (tecla)
    {
    case ALLEGRO_KEY_Q:
        mural->molduraSelecionada = 0;
        return;
    case ALLEGRO_KEY_W:
        mural->molduraSelecionada = 1;
        return;
    case ALLEGRO_KEY_E:
        mural->molduraSelecionada = 2;
        return;
    case ALLEGRO_KEY_A:
        mural->molduraSelecionada = 3;
        return;
    case ALLEGRO_KEY_S:
        mural->molduraSelecionada = 4;
        return;
    case ALLEGRO_KEY_D:
        mural->molduraSelecionada = 5;
        return;
    }

    if (tecla == ALLEGRO_KEY_R)
    {
        mural->leitura = mural->selecionado;
        return;
    }

    int destino = mural->molduraSelecionada;

    if (tecla == ALLEGRO_KEY_BACKSPACE)
    {
        if (mural->ordem[destino] != 0)
        {
            mural->ordem[destino] = 0;
            mural->preenchidos--;
        }
        return;
    }

    if (tecla != ALLEGRO_KEY_SPACE)
    {
        return;
    }

    int numeroDocumento = mural->selecionado + 1;

    if (mural->ordem[destino] == numeroDocumento)
    {
        return;
    }

    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        if (mural->ordem[i] == numeroDocumento)
        {
            mural->ordem[i] = 0;
            mural->preenchidos--;
            break;
        }
    }

    if (mural->ordem[destino] == 0)
    {
        mural->preenchidos++;
    }

    mural->ordem[destino] = numeroDocumento;
    mural->erro = 0;

    if (mural->preenchidos < TOTAL_DOCUMENTOS_SALA3)
    {
        return;
    }

    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        if (mural->ordem[i] != ordemCorreta[i])
        {
            int salaReiniciada = perderVida(jogador);

            for (int j = 0; j < TOTAL_DOCUMENTOS_SALA3; j++)
            {
                mural->ordem[j] = 0;
            }

            mural->preenchidos = 0;
            mural->selecionado = 0;
            mural->molduraSelecionada = 0;
            mural->erro = 1;

            if (salaReiniciada)
            {
                // zerou as vidas: restaura o desafio da Sala 3 inteira
                for (int j = 0; j < TOTAL_DOCUMENTOS_SALA3; j++)
                {
                    documentos[j].coletado = 0;
                }

                mural->aberto = 0;
                mural->cardAberto = 0;
                mural->leitura = -1;
                mural->erro = 0;
            }
            return;
        }
    }

    mural->cardAberto = 1;
}

void desenharCardSala3(ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonte_titulo)
{
    const char *textoCard =
        "Durante o Holocausto, o regime nazista usou a rede ferroviária "
        "para deportar judeus à força. Em julho de 1942, começaram as "
        "deportações em massa do gueto de Varsóvia. A maioria das "
        "pessoas deportadas nessa operação foi enviada ao centro de "
        "extermínio de Treblinka.";

    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                             al_map_rgba(0, 0, 0, 170));

    al_draw_filled_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                                     al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                              al_map_rgba(210, 190, 150, 200), 2);

    al_draw_text(fonte_titulo, al_map_rgb(190, 45, 37),
                 LARGURA_TELA / 2, 195, ALLEGRO_ALIGN_CENTER,
                 "VOCÊ SABIA?");

    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196),
                           LARGURA_TELA / 2, 270, 680, 28,
                           ALLEGRO_ALIGN_CENTER, textoCard);

    al_draw_text(fonte, al_map_rgb(150, 145, 135),
                 LARGURA_TELA / 2, 495, ALLEGRO_ALIGN_CENTER,
                 "[ESPAÇO] continuar");
}

void desenharMuralSala3(const MuralSala3 *mural, ALLEGRO_FONT *fonte)
{
    const int molduraX[TOTAL_DOCUMENTOS_SALA3] = {565, 647, 726, 565, 647, 726};
    const int molduraY[TOTAL_DOCUMENTOS_SALA3] = {204, 204, 204, 270, 270, 270};
    const char *teclasMoldura[TOTAL_DOCUMENTOS_SALA3] = {"Q", "W", "E", "A", "S", "D"};
    ALLEGRO_COLOR texto = al_map_rgb(235, 209, 153);
    ALLEGRO_COLOR destaque = al_map_rgb(255, 190, 75);

    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        int numeroDocumento = mural->ordem[i];

        if (numeroDocumento != 0)
        {
            ALLEGRO_BITMAP *imagem = mural->miniaturas[numeroDocumento - 1];

            al_draw_scaled_bitmap(imagem,
                                  0, 0, al_get_bitmap_width(imagem), al_get_bitmap_height(imagem),
                                  molduraX[i] - 16, molduraY[i] - 20, 32, 40, 0);
        }
        else
        {
            al_draw_text(fonte, texto, molduraX[i], molduraY[i] - 10,
                         ALLEGRO_ALIGN_CENTER, teclasMoldura[i]);
        }

        if (i == mural->molduraSelecionada)
        {
            al_draw_rectangle(molduraX[i] - 26, molduraY[i] - 22,
                              molduraX[i] + 26, molduraY[i] + 22,
                              destaque, 2);
        }
    }

    al_draw_filled_rectangle(260, 440, 1020, 700, al_map_rgb(23, 18, 14));

    al_draw_text(fonte, texto, 640, 452, ALLEGRO_ALIGN_CENTER,
                 "Ordene por data. Quando os periodos se sobrepuserem, siga o percurso.");

    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        int x = 361 + i * 100;
        int usado = 0;
        ALLEGRO_BITMAP *imagem = mural->miniaturas[i];

        for (int j = 0; j < TOTAL_DOCUMENTOS_SALA3; j++)
        {
            if (mural->ordem[j] == i + 1)
            {
                usado = 1;
                break;
            }
        }

        if (i == mural->selecionado)
        {
            al_draw_rectangle(x - 4, 486, x + 62, 568, destaque, 2);
        }

        al_draw_scaled_bitmap(imagem,
                              0, 0, al_get_bitmap_width(imagem), al_get_bitmap_height(imagem),
                              x, 490, 58, 73, 0);

        al_draw_textf(fonte, texto, x + 29, 575, ALLEGRO_ALIGN_CENTER,
                      "%d%s", i + 1, usado ? " OK" : "");
    }

    al_draw_text(fonte, texto, 640, 610, ALLEGRO_ALIGN_CENTER,
                 "1 a 6: papel | QWE / ASD: moldura | R: ler");
    al_draw_text(fonte, texto, 640, 636, ALLEGRO_ALIGN_CENTER,
                 "Espaco: colocar | Backspace: retirar");

    if (mural->erro)
    {
        al_draw_text(fonte, al_map_rgb(255, 150, 130),
                     640, 662, ALLEGRO_ALIGN_CENTER,
                     "Ordem incorreta. Mural vazio. Tente novamente.");
    }
}

// desenha a sala 3 com o jogador, o fundo e o HUD

void desenharSala3(Jogador *jogador, ALLEGRO_BITMAP *fundoGalpao,
                   ALLEGRO_BITMAP *spritesheet, ALLEGRO_FONT *fonte,
                   const DocumentoSala3 documentos[])
{
    int totalColetado = 0;

    desenharCenario(fundoGalpao);

    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        if (documentos[i].coletado)
        {
            totalColetado++;
        }
        else
        {
            ALLEGRO_BITMAP *imagem = documentos[i].imagemChao;

            al_draw_scaled_bitmap(imagem,
                                  0, 0, al_get_bitmap_width(imagem), al_get_bitmap_height(imagem),
                                  documentos[i].x - 16, documentos[i].y - 20,
                                  32, 40, 0);
        }
    }

    desenharJogador(jogador, spritesheet);
    desenharHUD(jogador, fonte);

    if (totalColetado == TOTAL_DOCUMENTOS_SALA3)
    {
        al_draw_text(fonte, al_map_rgb(235, 209, 153),
                     LARGURA_TELA / 2, 90, ALLEGRO_ALIGN_CENTER,
                     "6/6 documentos. Va ate o mural e aperte Espaco.");
    }
    else
    {
        al_draw_textf(fonte, al_map_rgb(235, 209, 153),
                      LARGURA_TELA / 2, 90, ALLEGRO_ALIGN_CENTER,
                      "Documentos %d/%d | Espaco para pegar",
                      totalColetado, TOTAL_DOCUMENTOS_SALA3);
    }
}

// fim da sala 3: o jogador leu todos os documentos, colocou eles na ordem correta e abriu a porta

// SALA 4
typedef struct
{
    ALLEGRO_BITMAP *fundo;
    ALLEGRO_BITMAP *img[TOTAL_IMG4];
} Imagens4;

typedef struct
{
    const char *titulo;
    const char *texto;
    int imagem;
} Item4;

typedef struct
{
    int tipo;
    float x, y, raio;
    int coletado;
    Item4 item;
    float imgX, imgY;
    float marcaX, marcaY;
} Ponto4;

typedef struct
{
    const char *titulo;
    const char *texto;
    const char *opcoes[TOTAL_OPCOES4];
    int correta;
} Pergunta4;

typedef struct
{
    int estado;
    Ponto4 pontos[TOTAL_PONTOS4];
    Item4 inventario[MAX_INV4];
    int qtdInv, pontoAtivo, opcaoMenu;
    const char *tituloAtivo, *textoAtivo;
    char buffer[240];
    int voltaInventario, cursorInv, colhidosObj, colhidosDoc;
    int lousaResolvida, dossieConcluido;
    int lousa[TOTAL_OBJ4], qtdColocados, cursorLousa;
    int pergunta, opcaoP, espera, acertou, reiniciar;
    int tempo, tempoPorta;
} Sala4;

static const char *TXT_MALA4 =
    "Antes de qualquer registro no campo, os deportados chegavam trazendo suas malas e pertences pessoais. "
    "A viagem até Auschwitz-Birkenau marcava o início de um processo de separação de suas vidas anteriores.";
static const char *TXT_FICHA4 =
    "Depois da viagem, informações sobre o transporte e a chegada dos deportados eram registradas em documentos. "
    "Essas fichas faziam parte da organização burocrática das deportações.";
static const char *TXT_FOTO4 =
    "Na plataforma de chegada, os deportados eram separados em grupos por oficiais SS. "
    "Esse processo ficou conhecido como seleção e determinava destinos diferentes para as pessoas.";
static const char *TXT_TRIAGEM4 =
    "Após a chegada e a separação, os oficiais SS realizavam avaliações desumanas, impondo destinos diferentes aos deportados. "
    "Muitas dessas decisões envolviam a possibilidade de permanecer no campo como prisioneiro ou ser enviado diretamente à morte.";
static const char *TXT_LISTA4 =
    "Depois da seleção, as pessoas admitidas como prisioneiras eram registradas no campo e recebiam números de identificação. "
    "Nem todos os deportados passavam por esse registro.";
static const char *TXT_DOC4[TOTAL_DOC4] = {
    "Os prisioneiros admitidos no campo recebiam números de identificação, utilizados nos registros e no controle administrativo.",
    "Os blocos possuíam registros administrativos que documentavam informações sobre seu funcionamento e suas atividades.",
    "Documentos históricos registraram experimentos médicos realizados por médicos nazistas sem o consentimento das pessoas submetidas a essas práticas, violando princípios fundamentais da dignidade humana.",
    "Os relatos dos sobreviventes ajudam a preservar a memória das vítimas e documentar acontecimentos vivenciados nos campos.",
    "Após o fim da guerra, documentos e testemunhos foram utilizados em investigações e julgamentos para esclarecer os crimes cometidos e responsabilizar os envolvidos."};
static const char *TITULO_DOC4[TOTAL_DOC4] = {
    "Ficha de identificação", "Registro administrativo do bloco",
    "Relatório sobre experimentos", "Testemunho de sobrevivente",
    "Documento de investigação posterior"};
static const char *EVENTOS4[TOTAL_OBJ4] = {
    "Mala", "Ficha de chegada", "Fotografia", "Relatório de triagem", "Lista numerada"};
static const int LISTA_EVENTOS4[TOTAL_OBJ4] = {3, 0, 4, 2, 1};
static const Pergunta4 PERGUNTAS4[TOTAL_PERG4] = {
    {"Ficha de identificação", "Uma ficha apresenta o número de identificação de um prisioneiro admitido em Auschwitz. O que esse documento representa?", {"Um documento utilizado para identificar e controlar os prisioneiros.", "Um comprovante de liberdade concedida pelo campo.", "Uma autorização para que o prisioneiro retornasse à sua família."}, 0},
    {"Registro administrativo do bloco", "O registro administrativo apresenta informações sobre o funcionamento do bloco. O que podemos compreender por meio dele?", {"Que o bloco funcionava sem qualquer organização.", "Que existiam registros e procedimentos administrativos dentro do campo.", "Que os documentos eram utilizados exclusivamente para correspondências familiares."}, 1},
    {"Relatório sobre experimentos", "Os relatórios sobre experimentos médicos realizados por médicos nazistas revelam qual violação?", {"A falta de equipamentos modernos nos hospitais.", "A ausência de consentimento e o desrespeito à dignidade humana.", "A dificuldade de organizar os registros dos pacientes."}, 1},
    {"Testemunho de sobrevivente", "Por que os testemunhos dos sobreviventes são importantes para compreender o que aconteceu nos campos?", {"Porque substituem todos os documentos históricos.", "Porque apresentam relatos pessoais que ajudam a documentar e compreender os acontecimentos.", "Porque serviam como registros administrativos dos oficiais SS."}, 1},
    {"Documento de investigação posterior", "Após a Segunda Guerra Mundial, documentos e testemunhos foram utilizados em investigações e julgamentos. Qual era a importância dessas evidências?", {"Apagar os acontecimentos registrados durante a guerra.", "Responsabilizar os envolvidos e documentar os crimes cometidos.", "Reorganizar os registros administrativos dos campos."}, 1}};
static const char *CODIGO_TEXTO1_4 =
    "Durante a Segunda Guerra Mundial, médicos nazistas realizaram experimentos em seres humanos sem consentimento. "
    "Após a guerra, o julgamento desses médicos contribuiu para a formulação do Código de Nuremberg, em 1947.";
static const char *CODIGO_TEXTO2_4 =
    "Esse código estabeleceu princípios éticos para pesquisas envolvendo seres humanos, destacando a importância do consentimento voluntário.";
static const Item4 ITEM_CARTAO4 = {
    "Cartão de Registro e Trabalho",
    "Cartão usado para controlar o registro e o trabalho dos prisioneiros. Atenção: este item é fictício, foi criado só para a progressão do jogo e não é um documento histórico real.",
    -1};

int carregarImagens4(Imagens4 *im)
{
    const char *arquivos[TOTAL_IMG4] = {ARQ_MALA, ARQ_FICHA_CHEGADA, ARQ_FOTOGRAFIA,
                                        ARQ_RELAT_TRIAGEM, ARQ_LISTA_REG, ARQ_PILHA_PAPEIS};
    int i;
    im->fundo = al_load_bitmap(ARQ_FUNDO_SALA4);
    if (im->fundo == NULL)
    {
        fprintf(stderr, "Erro ao carregar o fundo da Sala 4: %s\n", ARQ_FUNDO_SALA4);
        return 0;
    }
    for (i = 0; i < TOTAL_IMG4; i++)
    {
        im->img[i] = al_load_bitmap(arquivos[i]);
        if (im->img[i] == NULL)
        {
            fprintf(stderr, "Erro ao carregar imagem da Sala 4: %s\n", arquivos[i]);
            return 0;
        }
    }
    return 1;
}

void liberarImagens4(Imagens4 *im)
{
    int i;
    for (i = 0; i < TOTAL_IMG4; i++)
    {
        if (im->img[i] != NULL)
            al_destroy_bitmap(im->img[i]);
        im->img[i] = NULL;
    }
    if (im->fundo != NULL)
        al_destroy_bitmap(im->fundo);
    im->fundo = NULL;
}

void definirPonto4(Ponto4 *p, int tipo, float x, float y, float raio)
{
    p->tipo = tipo;
    p->x = x;
    p->y = y;
    p->raio = raio;
    p->coletado = 0;
    p->item.titulo = "";
    p->item.texto = "";
    p->item.imagem = -1;
    p->imgX = p->imgY = p->marcaX = p->marcaY = 0;
}

void definirObjeto4(Ponto4 *p, float x, const char *titulo, const char *texto, int imagem)
{
    definirPonto4(p, P4_OBJETO, x, 430, RAIO4);
    p->item.titulo = titulo;
    p->item.texto = texto;
    p->item.imagem = imagem;
    p->imgX = x;
    p->imgY = 297;
}

void definirDoc4(Ponto4 *p, float x, float y, float mx, float my, int indice)
{
    definirPonto4(p, P4_DOC, x, y, RAIO4);
    p->item.titulo = TITULO_DOC4[indice];
    p->item.texto = TXT_DOC4[indice];
    p->item.imagem = IMG_PILHA;
    p->marcaX = mx;
    p->marcaY = my;
}

void iniciarSala4(Sala4 *s)
{
    int i;
    memset(s, 0, sizeof(*s));
    s->estado = ESTADO4_JOGANDO;
    s->pontoAtivo = -1;
    s->tituloAtivo = "";
    s->textoAtivo = "";
    for (i = 0; i < TOTAL_OBJ4; i++)
        s->lousa[i] = -1;
    definirObjeto4(&s->pontos[0], 98, "Mala", TXT_MALA4, IMG_MALA);
    definirObjeto4(&s->pontos[1], 152, "Lista numerada", TXT_LISTA4, IMG_LISTA);
    definirObjeto4(&s->pontos[2], 205, "Fotografia", TXT_FOTO4, IMG_FOTO);
    definirObjeto4(&s->pontos[3], 259, "Relatório de triagem", TXT_TRIAGEM4, IMG_RELAT);
    definirObjeto4(&s->pontos[4], 313, "Ficha de chegada", TXT_FICHA4, IMG_FICHA);
    definirPonto4(&s->pontos[5], P4_LOUSA, 482, 430, 85);
    definirDoc4(&s->pontos[6], 690, 430, 652, 250, 0);
    definirDoc4(&s->pontos[7], 780, 430, 752, 260, 1);
    definirDoc4(&s->pontos[8], 885, 430, 932, 215, 2);
    definirDoc4(&s->pontos[9], 1040, 560, 1141, 520, 3);
    definirDoc4(&s->pontos[10], 1090, 685, 1205, 640, 4);
    definirPonto4(&s->pontos[11], P4_MESA, 990, 430, RAIO4);
    definirPonto4(&s->pontos[12], P4_GAVETA, 1110, 430, RAIO4);
    s->pontos[12].marcaX = 1112;
    s->pontos[12].marcaY = 280;
    definirPonto4(&s->pontos[13], P4_PORTA, 1228, 440, RAIO4);
    s->pontos[13].marcaX = 1245;
    s->pontos[13].marcaY = 300;
}

int bloqueado4(float x, float y)
{
    if (x < 142 && y > 463)
        return 1;
    if (x > 1069 && x < 1214 && y > 500 && y < 613)
        return 1;
    if (x > 1145 && y > 600)
        return 1;
    if (x > 1233 && y > 486)
        return 1;
    return 0;
}

void moverJogadorSala4(Jogador *j, int lousaResolvida, ALLEGRO_KEYBOARD_STATE *teclado)
{
    float vel = j->velocidade, nx = j->x, ny = j->y;
    float limiteDir = lousaResolvida ? LIMITE4_DIR : BARREIRA4_X;
    int andando = 0, trocaFrame = 10;
    if (al_key_down(teclado, ALLEGRO_KEY_LSHIFT) || al_key_down(teclado, ALLEGRO_KEY_RSHIFT))
    {
        j->furtivo = 1;
        vel /= 2;
        trocaFrame = 20;
    }
    else
        j->furtivo = 0;
    if (al_key_down(teclado, ALLEGRO_KEY_LEFT) || al_key_down(teclado, ALLEGRO_KEY_A))
    {
        nx -= vel;
        j->direcao = 1;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_RIGHT) || al_key_down(teclado, ALLEGRO_KEY_D))
    {
        nx += vel;
        j->direcao = 3;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_UP) || al_key_down(teclado, ALLEGRO_KEY_W))
    {
        ny -= vel;
        j->direcao = 2;
        andando = 1;
    }
    if (al_key_down(teclado, ALLEGRO_KEY_DOWN) || al_key_down(teclado, ALLEGRO_KEY_S))
    {
        ny += vel;
        j->direcao = 0;
        andando = 1;
    }
    if (nx < LIMITE4_ESQ)
        nx = LIMITE4_ESQ;
    if (nx > limiteDir)
        nx = limiteDir;
    if (ny < LIMITE4_CIMA)
        ny = LIMITE4_CIMA;
    if (ny > LIMITE4_BAIXO)
        ny = LIMITE4_BAIXO;
    if (!bloqueado4(nx, j->y))
        j->x = nx;
    if (!bloqueado4(j->x, ny))
        j->y = ny;
    if (andando)
    {
        j->contador++;
        if (j->frame == 0)
            j->frame = 1;
        if (j->contador >= trocaFrame)
        {
            j->contador = 0;
            j->frame = (j->frame == 1) ? 2 : 1;
        }
    }
    else
    {
        j->frame = 0;
        j->contador = 0;
    }
}

void mostrarAviso4(Sala4 *s, const char *titulo, const char *texto)
{
    s->tituloAtivo = titulo;
    s->textoAtivo = texto;
    s->voltaInventario = 0;
    s->estado = ESTADO4_LENDO;
}

int pontoDisponivel4(Sala4 *s, Ponto4 *p)
{
    if (p->tipo == P4_OBJETO || p->tipo == P4_DOC)
        return !p->coletado;
    if (p->tipo == P4_LOUSA)
        return !s->lousaResolvida;
    if (p->tipo == P4_MESA)
        return !s->dossieConcluido;
    if (p->tipo == P4_GAVETA)
        return !p->coletado;
    return 1;
}

int pontoProximo4(Jogador *j, Sala4 *s)
{
    int i, melhor = -1;
    float menor = 0;
    for (i = 0; i < TOTAL_PONTOS4; i++)
    {
        float dx = j->x - s->pontos[i].x, dy = j->y - s->pontos[i].y;
        float d = dx * dx + dy * dy;
        if (pontoDisponivel4(s, &s->pontos[i]) && d <= s->pontos[i].raio * s->pontos[i].raio &&
            (melhor == -1 || d < menor))
        {
            melhor = i;
            menor = d;
        }
    }
    return melhor;
}

void guardarItem4(Sala4 *s, Item4 item)
{
    if (s->qtdInv < MAX_INV4)
        s->inventario[s->qtdInv++] = item;
}

void interagirSala4(Sala4 *s, Jogador *j)
{
    int i = pontoProximo4(j, s);
    Ponto4 *p;
    if (i == -1)
        return;
    p = &s->pontos[i];
    s->pontoAtivo = i;
    if (p->tipo == P4_OBJETO || p->tipo == P4_DOC)
    {
        s->opcaoMenu = 0;
        s->estado = ESTADO4_MENU;
    }
    else if (p->tipo == P4_LOUSA)
    {
        if (s->colhidosObj < TOTAL_OBJ4)
        {
            snprintf(s->buffer, sizeof(s->buffer), "A lousa ainda está bloqueada. Inspecione e recolha os 5 objetos da mesa para liberar. Faltam %d.", TOTAL_OBJ4 - s->colhidosObj);
            mostrarAviso4(s, "Lousa bloqueada", s->buffer);
        }
        else
        {
            s->cursorLousa = 0;
            s->espera = 0;
            s->estado = ESTADO4_LOUSA;
        }
    }
    else if (p->tipo == P4_MESA)
    {
        if (s->colhidosDoc < TOTAL_DOC4)
        {
            snprintf(s->buffer, sizeof(s->buffer), "O dossiê ainda não abre. Procure os 5 documentos do bloco médico e recolha todos. Faltam %d.", TOTAL_DOC4 - s->colhidosDoc);
            mostrarAviso4(s, "Mesa do dossiê", s->buffer);
        }
        else
        {
            s->opcaoP = 0;
            s->espera = 0;
            s->estado = ESTADO4_PERGUNTAS;
        }
    }
    else if (p->tipo == P4_GAVETA)
    {
        if (!s->dossieConcluido)
            mostrarAviso4(s, "Gaveta de arquivos", "A gaveta está trancada. Termine o dossiê na mesa para conseguir abrir.");
        else
        {
            guardarItem4(s, ITEM_CARTAO4);
            p->coletado = 1;
            mostrarAviso4(s, "Cartão de Registro e Trabalho", "Você recolheu o Cartão de Registro e Trabalho e ele foi para o inventário. A porta de saída foi liberada!");
        }
    }
    else if (p->tipo == P4_PORTA)
    {
        if (!s->pontos[12].coletado)
            mostrarAviso4(s, "Porta de saída", "A porta está trancada. Você precisa do Cartão de Registro e Trabalho, que fica na gaveta de arquivos.");
        else
        {
            s->tempoPorta = 0;
            s->estado = ESTADO4_PORTA;
        }
    }
}

void confirmarMenu4(Sala4 *s)
{
    Ponto4 *p = &s->pontos[s->pontoAtivo];
    if (s->opcaoMenu == 0)
    {
        s->tituloAtivo = p->item.titulo;
        s->textoAtivo = p->item.texto;
        s->voltaInventario = 0;
        s->estado = ESTADO4_LENDO;
    }
    else
    {
        guardarItem4(s, p->item);
        p->coletado = 1;
        s->estado = ESTADO4_JOGANDO;
        if (p->tipo == P4_OBJETO)
        {
            s->colhidosObj++;
            if (s->colhidosObj == TOTAL_OBJ4)
                mostrarAviso4(s, "Lousa liberada", "Você recolheu os 5 objetos. A lousa foi liberada. Se esquecer alguma informação, aperte [I], escolha um objeto no inventário e inspecione de novo.");
        }
        else
        {
            s->colhidosDoc++;
            if (s->colhidosDoc == TOTAL_DOC4)
                mostrarAviso4(s, "Dossiê liberado", "Você recolheu os 5 documentos. A mesa do dossiê foi liberada: vá até ela e aperte [ESPAÇO].");
        }
    }
}

void abrirInventario4(Sala4 *s)
{
    s->cursorInv = 0;
    s->estado = ESTADO4_INVENTARIO;
}

int montarRestantes4(Sala4 *s, int rest[])
{
    int i, k, n = 0;
    for (i = 0; i < TOTAL_OBJ4; i++)
    {
        int ev = LISTA_EVENTOS4[i], usado = 0;
        for (k = 0; k < s->qtdColocados; k++)
            if (s->lousa[k] == ev)
                usado = 1;
        if (!usado)
            rest[n++] = ev;
    }
    return n;
}

void limparLousa4(Sala4 *s)
{
    int i;
    for (i = 0; i < TOTAL_OBJ4; i++)
        s->lousa[i] = -1;
    s->qtdColocados = 0;
    s->cursorLousa = 0;
}

void colocarEvento4(Sala4 *s, Jogador *j)
{
    int rest[TOTAL_OBJ4], n, i;
    if (s->espera > 0)
        return;
    n = montarRestantes4(s, rest);
    if (n == 0)
        return;
    if (s->cursorLousa >= n)
        s->cursorLousa = n - 1;
    s->lousa[s->qtdColocados++] = rest[s->cursorLousa];
    if (s->cursorLousa > n - 2)
        s->cursorLousa = 0;
    if (s->qtdColocados == TOTAL_OBJ4)
    {
        s->acertou = 1;
        for (i = 0; i < TOTAL_OBJ4; i++)
            if (s->lousa[i] != i)
                s->acertou = 0;
        if (!s->acertou)
            s->reiniciar = perderVida(j);
        s->espera = ESPERA4;
    }
}

void tirarEvento4(Sala4 *s)
{
    if (s->espera == 0 && s->qtdColocados > 0)
    {
        s->lousa[--s->qtdColocados] = -1;
        s->cursorLousa = 0;
    }
}

void confirmarPergunta4(Sala4 *s, Jogador *j)
{
    if (s->espera > 0)
        return;
    s->acertou = (s->opcaoP == PERGUNTAS4[s->pergunta].correta);
    if (s->acertou)
        s->espera = ESPERA_ACERTO4;
    else
    {
        s->espera = ESPERA_ERRO4;
        s->reiniciar = perderVida(j);
    }
}

void teclasSala4(Sala4 *s, Jogador *j, int tecla)
{
    int esq = tecla == ALLEGRO_KEY_LEFT || tecla == ALLEGRO_KEY_A;
    int dir = tecla == ALLEGRO_KEY_RIGHT || tecla == ALLEGRO_KEY_D;
    int cima = tecla == ALLEGRO_KEY_UP || tecla == ALLEGRO_KEY_W;
    int baixo = tecla == ALLEGRO_KEY_DOWN || tecla == ALLEGRO_KEY_S;
    int espaco = tecla == ALLEGRO_KEY_SPACE;
    if (s->estado == ESTADO4_JOGANDO)
    {
        if (espaco)
            interagirSala4(s, j);
        if (tecla == ALLEGRO_KEY_I)
            abrirInventario4(s);
    }
    else if (s->estado == ESTADO4_MENU)
    {
        if (esq || cima)
            s->opcaoMenu = 0;
        if (dir || baixo)
            s->opcaoMenu = 1;
        if (tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO4_JOGANDO;
        if (espaco)
            confirmarMenu4(s);
    }
    else if (s->estado == ESTADO4_LENDO)
    {
        if (espaco || tecla == ALLEGRO_KEY_Q)
            s->estado = s->voltaInventario ? ESTADO4_INVENTARIO : ESTADO4_JOGANDO;
    }
    else if (s->estado == ESTADO4_INVENTARIO)
    {
        if (esq && s->cursorInv > 0)
            s->cursorInv--;
        if (dir && s->cursorInv < s->qtdInv - 1)
            s->cursorInv++;
        if (cima && s->cursorInv >= COLUNAS_INV4)
            s->cursorInv -= COLUNAS_INV4;
        if (baixo && s->cursorInv + COLUNAS_INV4 < s->qtdInv)
            s->cursorInv += COLUNAS_INV4;
        if (tecla == ALLEGRO_KEY_I || tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO4_JOGANDO;
        if (espaco && s->qtdInv > 0)
        {
            s->tituloAtivo = s->inventario[s->cursorInv].titulo;
            s->textoAtivo = s->inventario[s->cursorInv].texto;
            s->voltaInventario = 1;
            s->estado = ESTADO4_LENDO;
        }
    }
    else if (s->estado == ESTADO4_LOUSA && s->espera == 0)
    {
        int rest[TOTAL_OBJ4], n = montarRestantes4(s, rest);
        if (cima && n > 0)
            s->cursorLousa = (s->cursorLousa + n - 1) % n;
        if (baixo && n > 0)
            s->cursorLousa = (s->cursorLousa + 1) % n;
        if (espaco)
            colocarEvento4(s, j);
        if (tecla == ALLEGRO_KEY_BACKSPACE)
            tirarEvento4(s);
        if (tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO4_JOGANDO;
    }
    else if (s->estado == ESTADO4_PERGUNTAS && s->espera == 0)
    {
        if (cima)
            s->opcaoP = (s->opcaoP + TOTAL_OPCOES4 - 1) % TOTAL_OPCOES4;
        if (baixo)
            s->opcaoP = (s->opcaoP + 1) % TOTAL_OPCOES4;
        if (espaco)
            confirmarPergunta4(s, j);
        if (tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO4_JOGANDO;
    }
    else if (s->estado == ESTADO4_CODIGO && espaco)
    {
        s->dossieConcluido = 1;
        s->estado = ESTADO4_JOGANDO;
        mostrarAviso4(s, "Gaveta de arquivos", "A gaveta de arquivos foi desbloqueada. Vá até o armário cinza e recolha o Cartão de Registro e Trabalho.");
    }
}

void atualizarSala4(Sala4 *s, Jogador *j)
{
    s->tempo++;
    if (s->espera > 0)
    {
        s->espera--;
        if (s->espera == 0 && s->reiniciar)
        {
            iniciarSala4(s);
            j->x = 330;
            j->y = 600;
            j->direcao = 0;
            j->frame = 0;
            return;
        }
        if (s->espera == 0 && s->estado == ESTADO4_LOUSA)
        {
            if (s->acertou)
            {
                s->lousaResolvida = 1;
                s->estado = ESTADO4_JOGANDO;
                mostrarAviso4(s, "Sequência correta!", "A passagem para o bloco médico foi liberada. Agora procure os 5 documentos para inspecionar e recolher.");
            }
            else
                limparLousa4(s);
        }
        else if (s->espera == 0 && s->estado == ESTADO4_PERGUNTAS && s->acertou)
        {
            s->pergunta++;
            s->opcaoP = 0;
            if (s->pergunta >= TOTAL_PERG4)
                s->estado = ESTADO4_CODIGO;
        }
    }
    if (s->estado == ESTADO4_PORTA && ++s->tempoPorta >= PORTA4_DURACAO)
        s->estado = ESTADO4_CONCLUIDA;
}

void desenharImagem4(ALLEGRO_BITMAP *img, float cx, float cy, float escala)
{
    float w = al_get_bitmap_width(img), h = al_get_bitmap_height(img);
    al_draw_scaled_bitmap(img, 0, 0, w, h, cx - w * escala / 2, cy - h * escala / 2, w * escala, h * escala, 0);
}

void desenharImagemCabe4(ALLEGRO_BITMAP *img, float cx, float cy, float maxL, float maxA)
{
    float w = al_get_bitmap_width(img), h = al_get_bitmap_height(img);
    float escala = maxL / w;
    if (maxA / h < escala)
        escala = maxA / h;
    desenharImagem4(img, cx, cy, escala);
}

void desenharMarcador4(Sala4 *s, float x, float y)
{
    float raio = 6 + ((s->tempo / 15) % 2) * 2;
    al_draw_filled_circle(x, y, raio, al_map_rgb(240, 210, 120));
    al_draw_circle(x, y, raio + 4, al_map_rgb(240, 210, 120), 1);
}

void desenharObjetos4(Sala4 *s, Imagens4 *im)
{
    int i;
    for (i = 0; i < TOTAL_PONTOS4; i++)
    {
        Ponto4 *p = &s->pontos[i];
        if (p->tipo == P4_OBJETO && !p->coletado)
            desenharImagem4(im->img[p->item.imagem], p->imgX, p->imgY, ESC4);
    }
    desenharImagem4(im->img[IMG_PILHA], 969, 297, ESC4);
}

void desenharMarcadores4(Sala4 *s)
{
    int i;
    if (s->estado != ESTADO4_JOGANDO)
        return;
    for (i = 0; i < TOTAL_PONTOS4; i++)
    {
        Ponto4 *p = &s->pontos[i];
        if (p->tipo == P4_DOC && s->lousaResolvida && !p->coletado)
            desenharMarcador4(s, p->marcaX, p->marcaY);
        if (p->tipo == P4_GAVETA && s->dossieConcluido && !p->coletado)
            desenharMarcador4(s, p->marcaX, p->marcaY);
        if (p->tipo == P4_PORTA && s->pontos[12].coletado)
            desenharMarcador4(s, p->marcaX, p->marcaY);
    }
}

void desenharDicas4(Sala4 *s)
{
    if (s->estado != ESTADO4_JOGANDO || (s->tempo / 30) % 2 != 0)
        return;
    if (s->colhidosObj == TOTAL_OBJ4 && !s->lousaResolvida)
        al_draw_rectangle(349, 170, 617, 300, al_map_rgb(240, 210, 120), 3);
    if (s->colhidosDoc == TOTAL_DOC4 && !s->dossieConcluido)
        al_draw_rectangle(824, 280, 1057, 392, al_map_rgb(240, 210, 120), 3);
}

void desenharIconeSala4(Jogador *j, Sala4 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado != ESTADO4_JOGANDO || pontoProximo4(j, s) == -1 || (s->tempo / 30) % 2 != 0)
        return;
    float x = j->x, y = j->y - DESENHO_ALT - 40;
    al_draw_filled_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(20, 20, 20));
    al_draw_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(230, 230, 230), 2);
    al_draw_text(fonte, al_map_rgb(230, 230, 230), x, y + 4, ALLEGRO_ALIGN_CENTER, "ESPAÇO");
}

void desenharAvisoBarreira4(Jogador *j, Sala4 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado != ESTADO4_JOGANDO || s->lousaResolvida || j->x < BARREIRA4_X - 1)
        return;
    al_draw_filled_rectangle(j->x - 230, j->y - DESENHO_ALT - 40, j->x + 230, j->y - DESENHO_ALT - 12, al_map_rgb(20, 20, 20));
    al_draw_rectangle(j->x - 230, j->y - DESENHO_ALT - 40, j->x + 230, j->y - DESENHO_ALT - 12, al_map_rgb(200, 60, 50), 2);
    al_draw_text(fonte, al_map_rgb(230, 230, 230), j->x, j->y - DESENHO_ALT - 36, ALLEGRO_ALIGN_CENTER, "Passagem fechada: resolva a lousa");
}

void desenharProgressoSala4(Sala4 *s, ALLEGRO_FONT *fonte)
{
    int perg = s->pergunta > TOTAL_PERG4 ? TOTAL_PERG4 : s->pergunta;
    al_draw_filled_rounded_rectangle(520, 104, 760, 136, 8, 8, al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(520, 104, 760, 136, 8, 8, al_map_rgba(210, 190, 150, 150), 1);
    if (!s->lousaResolvida)
        al_draw_textf(fonte, al_map_rgb(238, 224, 196), 640, 112, ALLEGRO_ALIGN_CENTER, "OBJETOS %d/%d", s->colhidosObj, TOTAL_OBJ4);
    else if (s->colhidosDoc < TOTAL_DOC4)
        al_draw_textf(fonte, al_map_rgb(238, 224, 196), 640, 112, ALLEGRO_ALIGN_CENTER, "DOCUMENTOS %d/%d", s->colhidosDoc, TOTAL_DOC4);
    else if (!s->dossieConcluido)
        al_draw_textf(fonte, al_map_rgb(238, 224, 196), 640, 112, ALLEGRO_ALIGN_CENTER, "PERGUNTAS %d/%d", perg, TOTAL_PERG4);
    else
        al_draw_text(fonte, al_map_rgb(238, 224, 196), 640, 112, ALLEGRO_ALIGN_CENTER, "PEGUE O CARTÃO");
    al_draw_filled_rounded_rectangle(1020, 104, 1262, 136, 8, 8, al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(1020, 104, 1262, 136, 8, 8, al_map_rgba(210, 190, 150, 150), 1);
    al_draw_textf(fonte, al_map_rgb(238, 224, 196), 1250, 112, ALLEGRO_ALIGN_RIGHT, "[I] INVENTÁRIO %d", s->qtdInv);
}

void desenharPainelSala4(Sala4 *s, ALLEGRO_FONT *fonte)
{
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196), dourado = al_map_rgb(210, 190, 150), cinza = al_map_rgb(150, 145, 135);
    if (s->estado == ESTADO4_MENU)
    {
        Ponto4 *p = &s->pontos[s->pontoAtivo];
        al_draw_filled_rounded_rectangle(80, 560, 1200, 695, 12, 12, al_map_rgba(9, 12, 16, 235));
        al_draw_rounded_rectangle(80, 560, 1200, 695, 12, 12, al_map_rgba(210, 190, 150, 170), 1);
        al_draw_text(fonte, dourado, 105, 577, 0, p->item.titulo);
        if (s->opcaoMenu == 0)
            al_draw_filled_rounded_rectangle(105, 620, 305, 660, 6, 6, al_map_rgb(70, 58, 38));
        else
            al_draw_filled_rounded_rectangle(330, 620, 490, 660, 6, 6, al_map_rgb(70, 58, 38));
        al_draw_rounded_rectangle(105, 620, 305, 660, 6, 6, dourado, 1);
        al_draw_rounded_rectangle(330, 620, 490, 660, 6, 6, dourado, 1);
        al_draw_text(fonte, bege, 205, 630, ALLEGRO_ALIGN_CENTER, "INSPECIONAR");
        al_draw_text(fonte, bege, 410, 630, ALLEGRO_ALIGN_CENTER, "RECOLHER");
        al_draw_text(fonte, cinza, 1175, 668, ALLEGRO_ALIGN_RIGHT, "SETAS escolhem | [ESPAÇO] confirma | [Q] cancela");
    }
    else if (s->estado == ESTADO4_LENDO)
    {
        al_draw_filled_rounded_rectangle(80, 450, 1200, 695, 12, 12, al_map_rgba(9, 12, 16, 235));
        al_draw_rounded_rectangle(80, 450, 1200, 695, 12, 12, al_map_rgba(210, 190, 150, 170), 1);
        al_draw_text(fonte, dourado, 105, 467, 0, s->tituloAtivo);
        al_draw_multiline_text(fonte, bege, 105, 505, 1070, 26, 0, s->textoAtivo);
        al_draw_text(fonte, cinza, 1175, 668, ALLEGRO_ALIGN_RIGHT, "[ESPAÇO] fechar");
    }
}

void desenharLousa4(Sala4 *s, ALLEGRO_FONT *fonte)
{
    int i, n, rest[TOTAL_OBJ4];
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196), dourado = al_map_rgb(210, 190, 150), cinza = al_map_rgb(150, 145, 135);
    if (s->estado != ESTADO4_LOUSA)
        return;
    n = montarRestantes4(s, rest);
    al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rounded_rectangle(60, 110, 1220, 695, 12, 12, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(60, 110, 1220, 695, 12, 12, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte, dourado, 90, 128, 0, "LOUSA - ORGANIZE A SEQUÊNCIA");
    al_draw_multiline_text(fonte, bege, 90, 162, 1100, 26, 0, "Organize os objetos na ordem em que aparecem no processo de chegada ao campo.");
    for (i = 0; i < TOTAL_OBJ4; i++)
    {
        float x = 87 + i * 224;
        al_draw_filled_rounded_rectangle(x, 235, x + 210, 355, 8, 8, al_map_rgb(48, 38, 26));
        al_draw_rounded_rectangle(x, 235, x + 210, 355, 8, 8, dourado, 1);
        al_draw_textf(fonte, dourado, x + 12, 243, 0, "%d", i + 1);
        if (s->lousa[i] != -1)
            al_draw_multiline_text(fonte, bege, x + 12, 270, 186, 24, 0, EVENTOS4[s->lousa[i]]);
    }
    al_draw_text(fonte, dourado, 90, 375, 0, "Objetos que faltam:");
    for (i = 0; i < n; i++)
    {
        float y = 405 + i * 42;
        if (i == s->cursorLousa && s->espera == 0)
        {
            al_draw_filled_rounded_rectangle(90, y - 6, 1190, y + 30, 6, 6, al_map_rgb(70, 58, 38));
            al_draw_rounded_rectangle(90, y - 6, 1190, y + 30, 6, 6, dourado, 1);
        }
        al_draw_text(fonte, bege, 110, y + 2, 0, EVENTOS4[rest[i]]);
    }
    if (s->espera > 0)
        al_draw_text(fonte, s->acertou ? al_map_rgb(120, 170, 100) : al_map_rgb(200, 60, 50), 640, 625, ALLEGRO_ALIGN_CENTER, s->acertou ? "SEQUÊNCIA CORRETA!" : "Sequência errada. Você perdeu uma vida. Tente de novo.");
    else
        al_draw_text(fonte, cinza, 640, 655, ALLEGRO_ALIGN_CENTER, "SETAS escolhem | [ESPAÇO] coloca | [BACKSPACE] tira o último | [Q] fecha");
}

void desenharInventario4(Sala4 *s, Imagens4 *im, ALLEGRO_FONT *fonte)
{
    int i;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196), dourado = al_map_rgb(210, 190, 150);
    if (s->estado != ESTADO4_INVENTARIO)
        return;
    al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, 190));
    al_draw_filled_rounded_rectangle(140, 130, 1140, 600, 12, 12, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(140, 130, 1140, 600, 12, 12, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte, dourado, 170, 148, 0, "INVENTÁRIO");
    for (i = 0; i < MAX_INV4; i++)
    {
        float x = 215 + (i % COLUNAS_INV4) * 144, y = 195 + (i / COLUNAS_INV4) * 144;
        al_draw_filled_rounded_rectangle(x, y, x + 130, y + 130, 8, 8, al_map_rgb(48, 38, 26));
        al_draw_rounded_rectangle(x, y, x + 130, y + 130, 8, 8, al_map_rgba(210, 190, 150, 120), 1);
        if (i < s->qtdInv)
        {
            Item4 *it = &s->inventario[i];
            if (it->imagem >= 0)
                desenharImagemCabe4(im->img[it->imagem], x + 65, y + 65, 100, 80);
            else
            {
                al_draw_filled_rounded_rectangle(x + 20, y + 35, x + 110, y + 95, 4, 4, al_map_rgb(200, 180, 140));
                al_draw_text(fonte, al_map_rgb(60, 45, 25), x + 65, y + 55, ALLEGRO_ALIGN_CENTER, "CARTÃO");
            }
        }
        if (i == s->cursorInv)
            al_draw_rounded_rectangle(x, y, x + 130, y + 130, 8, 8, al_map_rgb(240, 210, 120), 3);
    }
    if (s->qtdInv == 0)
        al_draw_text(fonte, bege, 640, 480, ALLEGRO_ALIGN_CENTER, "Inventário vazio.");
    else
        al_draw_text(fonte, bege, 640, 490, ALLEGRO_ALIGN_CENTER, s->inventario[s->cursorInv].titulo);
    al_draw_text(fonte, bege, 640, 555, ALLEGRO_ALIGN_CENTER, "SETAS escolhem | [ESPAÇO] inspecionar | [I] fecha");
}

void desenharPerguntas4(Sala4 *s, ALLEGRO_FONT *fonte)
{
    int i;
    const Pergunta4 *q;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196), dourado = al_map_rgb(210, 190, 150);
    if (s->estado != ESTADO4_PERGUNTAS || s->pergunta >= TOTAL_PERG4)
        return;
    q = &PERGUNTAS4[s->pergunta];
    al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rounded_rectangle(70, 110, 1210, 700, 12, 12, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(70, 110, 1210, 700, 12, 12, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_textf(fonte, dourado, 100, 128, 0, "DOSSIÊ - PERGUNTA %d DE %d (%s)", s->pergunta + 1, TOTAL_PERG4, q->titulo);
    al_draw_multiline_text(fonte, bege, 100, 168, 1060, 26, 0, q->texto);
    for (i = 0; i < TOTAL_OPCOES4; i++)
    {
        float y = 270 + i * 72;
        if (i == s->opcaoP)
        {
            al_draw_filled_rounded_rectangle(100, y, 1180, y + 62, 6, 6, al_map_rgb(70, 58, 38));
            al_draw_rounded_rectangle(100, y, 1180, y + 62, 6, 6, dourado, 1);
        }
        al_draw_textf(fonte, bege, 120, y + 8, 0, "%c)", 'A' + i);
        al_draw_multiline_text(fonte, bege, 160, y + 8, 990, 24, 0, q->opcoes[i]);
    }
    if (s->espera > 0)
        al_draw_text(fonte, s->acertou ? al_map_rgb(120, 170, 100) : al_map_rgb(200, 60, 50), 640, 560, ALLEGRO_ALIGN_CENTER, s->acertou ? "CORRETO!" : "Resposta incorreta. Você perdeu uma vida. Tente novamente.");
    else
        al_draw_text(fonte, bege, 640, 655, ALLEGRO_ALIGN_CENTER, "SETAS cima/baixo escolhem | [ESPAÇO] confirma | [Q] fecha");
}

void desenharCodigo4(Sala4 *s, ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonteTitulo)
{
    if (s->estado != ESTADO4_CODIGO)
        return;
    al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, 190));
    al_draw_filled_rounded_rectangle(200, 120, 1080, 600, 14, 14, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(200, 120, 1080, 600, 14, 14, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonteTitulo, al_map_rgb(190, 45, 37), 640, 140, ALLEGRO_ALIGN_CENTER, "CÓDIGO DE NUREMBERG");
    al_draw_text(fonte, al_map_rgb(210, 190, 150), 640, 200, ALLEGRO_ALIGN_CENTER, "O médico prisioneiro explica:");
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), 240, 245, 800, 28, 0, CODIGO_TEXTO1_4);
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), 240, 385, 800, 28, 0, CODIGO_TEXTO2_4);
    al_draw_text(fonte, al_map_rgb(150, 145, 135), 640, 550, ALLEGRO_ALIGN_CENTER, "[ESPAÇO] continuar");
}

void desenharTransicaoSala4(Sala4 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado == ESTADO4_JOGANDO && s->tempo < FADE4_ENTRADA)
    {
        int alfa = 255 - s->tempo * 255 / FADE4_ENTRADA;
        al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO4_PORTA)
    {
        int alfa = s->tempoPorta * 255 / PORTA4_DURACAO;
        if (alfa > 255)
            alfa = 255;
        al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO4_CONCLUIDA)
    {
        al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgb(0, 0, 0));
        al_draw_text(fonte, al_map_rgb(238, 224, 196), 640, 360, ALLEGRO_ALIGN_CENTER, "SALA 5 - em construção");
    }
}

void desenharSala4(Sala4 *s, Jogador *j, Imagens4 *im, ALLEGRO_BITMAP *spritesheet,
                   ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonteTitulo, ALLEGRO_FONT *fonteDescricao)
{
    desenharCenario(im->fundo);
    desenharDicas4(s);
    desenharObjetos4(s, im);
    desenharMarcadores4(s);
    desenharJogador(j, spritesheet);
    desenharIconeSala4(j, s, fonte);
    desenharAvisoBarreira4(j, s, fonte);
    desenharHUD(j, fonte);
    desenharProgressoSala4(s, fonte);
    desenharPainelSala4(s, fonte);
    desenharIdentidade(fonteTitulo, fonteDescricao);
    desenharLousa4(s, fonte);
    desenharInventario4(s, im, fonte);
    desenharPerguntas4(s, fonte);
    desenharCodigo4(s, fonte, fonteTitulo);
    desenharFlash(j);
    desenharTransicaoSala4(s, fonte);
}

// fim da sala 4: o jogador precisa coletar os 5 documentos, resolver a lousa, responder as perguntas e pegar o cartão de registro e trabalho

// SALA 5
typedef struct
{
    ALLEGRO_BITMAP *fabrica;
    ALLEGRO_BITMAP *subsolo;
    ALLEGRO_BITMAP *capataz;
} Imagens5;

typedef struct
{
    float x, y;
    int lida;
} Estacao5; // estacao da linha (lida = ficha ja lida)
typedef struct
{
    float x, y;
    int coletado;
} Fragmento5; // pedaco da chave da cifra
typedef struct
{
    float alvoX, alvoY, y;
} Escombro5; // alvo no chao + altura da queda
typedef struct
{
    float x, y;
    int tempo;
} Poeira5; // poeira do impacto

typedef struct
{
    int estado;
    int checkpoint; // fase atual: onde o jogador volta se zerar as vidas
    int subsolo;    // 0 = fabrica, 1 = subsolo (qual fundo desenhar)
    int tempo, tempoPorta, semProgresso, vidasPerdidas;
    const char *aviso; // mensagem curta na tela
    int erroTempo;     // frames restantes da mensagem

    // painel de leitura (introducao, fichas, fragmentos)
    const char *tituloAtivo;
    const char *textoAtivo;
    int depois;          // estado para onde volta ao fechar o painel
    int iniciarAoFechar; // -1 = nenhum, senao inicia essa fase ao fechar
    int reiniciou;       // 1 = mostra "suas vidas acabaram"
    char buffer[300];
    char pares[24];

    Estacao5 estacoes[TOTAL_ESTACOES5];
    int lidas, avisoPainel, linhaLigada;
    int ordemPainel[TOTAL_ESTACOES5], qtdPainel, cursorPainel;
    int cicloCapataz, punido;

    Escombro5 escombros[TOTAL_ESCOMBROS5];
    Poeira5 poeiras[TOTAL_ESCOMBROS5];
    int protecao, padrao;

    Fragmento5 fragmentos[TOTAL_FRAGMENTOS5];
    int coletados;
    int pos, letra; // decifracao: posicao na mensagem e letra escolhida (0 = A)
} Sala5;

static const char *NOME_EST5[TOTAL_ESTACOES5] = {
    "Recebimento de material", "Montagem", "Expedição"};
static const char *TITULO_EST5[TOTAL_ESTACOES5] = {
    "Ficha: Recebimento de material", "Ficha: Montagem", "Ficha: Expedição"};
static const char *TXT_EST5[TOTAL_ESTACOES5] = {
    "Vagões descarregam carvão, minério e metal. Aqui o material chega bruto, ainda sem forma. Nada pode ser montado ou enviado antes de ser recebido. Prisioneiros e outros grupos submetidos à coerção eram usados em fábricas, minas e obras.",
    "O material bruto vira peças e equipamentos para a guerra. Só funciona depois que o material chegou, e o que sai daqui ainda precisa ser embalado e enviado. Os trabalhadores forçados eram vigiados o tempo todo e submetidos a jornadas exaustivas.",
    "O produto pronto é embalado e despachado para a indústria e o exército alemães. É a última etapa: só envia o que já foi montado."};

// ordem em que as estacoes aparecem na lista do painel (embaralhada de proposito)
static const int ORDEM_LISTA5[TOTAL_ESTACOES5] = {2, 0, 1};

static const char *TXT_INTRO_A5 =
    "Você foi colocado para trabalhar nesta fábrica de guerra. A linha está parada e o capataz vigia tudo: nos locais de trabalho forçado, quem chamava atenção era punido. "
    "Objetivo: leia as 3 fichas das estações (ESPAÇO perto delas) e religue a linha no PAINEL, na ordem certa. "
    "Quando aparecer SEGURE [SHIFT], o capataz vai olhar: abaixe a cabeça segurando SHIFT, parado ou andando. Se ele te vir de cabeça erguida, você perde 1 vida.";

static const char *TXT_DESTINO5 =
    "A linha voltou a funcionar. Tudo o que sai daqui segue para a indústria e o exército alemães. "
    "O trabalho forçado fazia parte da engrenagem da economia de guerra nazista, não era um efeito colateral. "
    "De repente, uma sirene começa a tocar...";

static const char *TXT_INTRO_B5 =
    "ALERTA AÉREO! Em 1944, aviões aliados bombardearam a região industrial perto de Auschwitz. A sirene tocou e o teto da fábrica está cedendo: destroços caem do alto. "
    "A SOMBRA no chão cresce e mostra onde cada pedaço vai cair. Fuja das sombras, corra até o ALÇAPÃO do abrigo, no canto direito, e aperte ESPAÇO. Ser atingido custa 1 vida.";

static const char *TXT_INTRO_C5 =
    "Você chegou ao subsolo. Aqui está Tadeusz, eletricista e membro de uma rede de resistência. Em 1944, o caos dos bombardeios abriu uma brecha para a resistência agir. "
    "Ele recebeu uma mensagem em código, mas a chave foi dividida em 3 pedaços escondidos pela sala. Ache os 3 pedaços (ESPAÇO perto deles) e depois fale com o Tadeusz.";

static const char *TXT_CIFRA5 =
    "A resistência escreveu a mensagem em código. Cada letra do código (linha de cima) vale outra letra verdadeira, e a CHAVE abaixo diz quais. "
    "Escolha a letra verdadeira da posição marcada com ^ e aperte ESPAÇO.";

// cifra de substituicao: letra da cifra -> letra verdadeira (10 pares)
static const char CIFRA5[] = "XKBFSVEIGD";
static const char CLARA5[] = "AMNHECROPT";
static const int INI_FRAG5[TOTAL_FRAGMENTOS5] = {0, 3, 6}; // cada fragmento revela alguns pares
static const int FIM_FRAG5[TOTAL_FRAGMENTOS5] = {3, 6, 10};
static const char *MENSAGEM5 = "AMANHECER NO PORTAO";
static const char *MENSAGEM_CIFRADA5 = "XKXBFSVSE BI GIEDXI";

static const char *CARD_TEXTO5 =
    "Em abril de 1943, prisioneiros do Gueto de Varsóvia organizaram uma revolta armada contra as forças nazistas, "
    "um dos maiores atos de resistência judaica do Holocausto. Muitos não judeus, os \"Justos entre as Nações\", "
    "também arriscaram a vida para esconder perseguidos.";

// posicoes dos destrocos (tabela fixa, sem aleatorio)
static const int TAB5_X[8] = {200, 480, 760, 1000, 340, 620, 900, 1140};
static const int TAB5_Y[8] = {520, 600, 480, 650, 640, 520, 580, 500};

int carregarImagens5(Imagens5 *im)
{
    im->fabrica = al_load_bitmap(ARQ_FUNDO_SALA5_FABRICA);
    im->subsolo = al_load_bitmap(ARQ_FUNDO_SALA5_SUBSOLO);
    im->capataz = al_load_bitmap(ARQ_CAPATAZ5);
    if (im->fabrica == NULL || im->subsolo == NULL || im->capataz == NULL)
    {
        fprintf(stderr, "Erro ao carregar as imagens da Sala 5\n");
        return 0;
    }
    return 1;
}

void liberarImagens5(Imagens5 *im)
{
    if (im->fabrica != NULL)
        al_destroy_bitmap(im->fabrica);
    if (im->subsolo != NULL)
        al_destroy_bitmap(im->subsolo);
    if (im->capataz != NULL)
        al_destroy_bitmap(im->capataz);
    im->fabrica = NULL;
    im->subsolo = NULL;
    im->capataz = NULL;
}

// 1 se o jogador esta a menos de "raio" pixels do ponto (x, y)
int perto5(Jogador *j, float x, float y, float raio)
{
    float dx = j->x - x;
    float dy = j->y - y;
    return dx * dx + dy * dy <= raio * raio;
}

// abre o painel de leitura (introducao, ficha, fragmento). "depois" = estado para onde volta ao fechar
void mostrar5(Sala5 *s, const char *titulo, const char *texto, int depois)
{
    s->tituloAtivo = titulo;
    s->textoAtivo = texto;
    s->depois = depois;
    s->estado = ESTADO5_LENDO;
}

// destroco volta para o topo com um novo alvo da tabela
void novoEscombro5(Sala5 *s, int i)
{
    s->escombros[i].alvoX = TAB5_X[s->padrao % 8];
    s->escombros[i].alvoY = TAB5_Y[s->padrao % 8];
    s->escombros[i].y = -40;
    s->padrao++;
}

void limparPainel5(Sala5 *s)
{
    int i;
    for (i = 0; i < TOTAL_ESTACOES5; i++)
        s->ordemPainel[i] = -1;
    s->qtdPainel = 0;
    s->cursorPainel = 0;
}

// prepara uma fase e mostra a introducao dela. Tambem e o CHECKPOINT:
// restaura a fase atual dentro da mesma sala
void iniciarFase5(Sala5 *s, Jogador *j, int fase)
{
    int i;
    s->checkpoint = fase;
    s->subsolo = (fase == ESTADO5_SUBSOLO);
    s->semProgresso = 0;
    s->erroTempo = 0;
    s->aviso = "";
    s->iniciarAoFechar = -1;

    if (fase == ESTADO5_FABRICA)
    {
        for (i = 0; i < TOTAL_ESTACOES5; i++)
            s->estacoes[i].lida = 0;
        s->lidas = 0;
        s->avisoPainel = 0;
        s->linhaLigada = 0;
        limparPainel5(s);
        s->cicloCapataz = 0;
        s->punido = 0;
        j->x = 150;
        j->y = 620;
        mostrar5(s, "Fábrica de guerra, 1943", TXT_INTRO_A5, ESTADO5_FABRICA);
    }
    else if (fase == ESTADO5_BOMBARDEIO)
    {
        s->protecao = 0;
        s->padrao = 0;
        for (i = 0; i < TOTAL_ESCOMBROS5; i++)
        {
            novoEscombro5(s, i);
            s->escombros[i].y = -40 - i * 60; // cada um cai em um momento
            s->poeiras[i].tempo = 0;
        }
        j->x = 100;
        j->y = 600;
        mostrar5(s, "ALERTA AÉREO!", TXT_INTRO_B5, ESTADO5_BOMBARDEIO);
    }
    else if (fase == ESTADO5_SUBSOLO)
    {
        for (i = 0; i < TOTAL_FRAGMENTOS5; i++)
            s->fragmentos[i].coletado = 0;
        s->coletados = 0;
        s->pos = 0;
        s->letra = 0;
        j->x = 150;
        j->y = 620;
        mostrar5(s, "Subsolo: a resistência", TXT_INTRO_C5, ESTADO5_SUBSOLO);
    }

    j->direcao = 0;
    j->frame = 0;
    j->contador = 0;
}

void iniciarSala5(Sala5 *s, Jogador *j)
{
    memset(s, 0, sizeof(*s));
    s->iniciarAoFechar = -1;
    s->estacoes[0].x = 220;
    s->estacoes[0].y = 500;
    s->estacoes[1].x = 600;
    s->estacoes[1].y = 500;
    s->estacoes[2].x = 930;
    s->estacoes[2].y = 500;
    s->fragmentos[0].x = 250;
    s->fragmentos[0].y = 600;
    s->fragmentos[1].x = 560;
    s->fragmentos[1].y = 500;
    s->fragmentos[2].x = 880;
    s->fragmentos[2].y = 640;

    // as vidas NAO sao restauradas: o jogador entra com as vidas que sobraram da sala 4
    iniciarFase5(s, j, ESTADO5_FABRICA);
}

// erro na sala 5: perderVida ja faz o flash vermelho e tira 1 vida.
// se as vidas zeraram, ela devolve 1 e restauramos a fase atual (checkpoint)
void errar5(Sala5 *s, Jogador *j, const char *motivo)
{
    s->vidasPerdidas++;
    if (perderVida(j))
    {
        iniciarFase5(s, j, s->checkpoint);
        s->reiniciou = 1;
    }
    else
    {
        s->aviso = motivo;
        s->erroTempo = MSG5_TEMPO;
    }
}

// reaproveita moverJogador (Shift ja reduz a velocidade) e so limita o chao
void moverJogadorSala5(Jogador *j, ALLEGRO_KEYBOARD_STATE *teclado)
{
    moverJogador(j, teclado);
    if (j->y < LIMITE5_CIMA)
        j->y = LIMITE5_CIMA;
}

void atualizarSala5(Sala5 *s, Jogador *j)
{
    int i;
    s->tempo++;
    if (s->erroTempo > 0)
        s->erroTempo--;
    for (i = 0; i < TOTAL_ESCOMBROS5; i++)
        if (s->poeiras[i].tempo > 0)
            s->poeiras[i].tempo--;

    if (s->estado == ESTADO5_FABRICA)
    {
        s->semProgresso++;
        s->cicloCapataz = (s->cicloCapataz + 1) % CAP5_CICLO;
        if (s->cicloCapataz == 0)
            s->punido = 0;

        // capataz olhando e o jogador NAO esta de cabeca baixa (Shift): perde 1 vida, uma vez por olhada
        if (s->cicloCapataz >= CAP5_OLHAR && !s->punido && !j->furtivo)
        {
            s->punido = 1;
            errar5(s, j, "O capataz viu você de cabeça erguida! Quando aparecer SEGURE [SHIFT], abaixe a cabeça.");
        }
    }
    else if (s->estado == ESTADO5_BOMBARDEIO)
    {
        if (s->protecao > 0)
            s->protecao--;
        for (i = 0; i < TOTAL_ESCOMBROS5; i++)
        {
            Escombro5 *e = &s->escombros[i];
            e->y = e->y + ESC5_VEL;
            if (e->y >= e->alvoY) // chegou no chao
            {
                s->poeiras[i].x = e->alvoX;
                s->poeiras[i].y = e->alvoY;
                s->poeiras[i].tempo = POEIRA5_DURACAO;
                if (s->protecao == 0 && perto5(j, e->alvoX, e->alvoY, ESC5_RAIO))
                {
                    s->protecao = ESC5_PROTECAO;
                    errar5(s, j, "Atingido por destroços! Fuja das sombras: elas mostram onde vai cair.");
                    return;
                }
                novoEscombro5(s, i);
            }
        }
    }
    else if (s->estado == ESTADO5_SUBSOLO)
    {
        s->semProgresso++;
    }
    else if (s->estado == ESTADO5_PORTA)
    {
        s->tempoPorta++;
        if (s->tempoPorta >= PORTA5_DURACAO)
            s->estado = ESTADO5_CONCLUIDA;
    }
}

int estacaoPerto5(Jogador *j, Sala5 *s)
{
    int i;
    for (i = 0; i < TOTAL_ESTACOES5; i++)
        if (perto5(j, s->estacoes[i].x, s->estacoes[i].y, RAIO5))
            return i;
    return -1;
}

int pertoDeAlgo5(Jogador *j, Sala5 *s)
{
    int i;
    if (s->estado == ESTADO5_FABRICA)
    {
        if (estacaoPerto5(j, s) != -1)
            return 1;
        if (perto5(j, PAINEL5_X, PAINEL5_Y, RAIO5))
            return 1;
    }
    if (s->estado == ESTADO5_BOMBARDEIO && perto5(j, ALCAPAO5_X, ALCAPAO5_Y, RAIO5 + 20))
        return 1;
    if (s->estado == ESTADO5_SUBSOLO)
    {
        for (i = 0; i < TOTAL_FRAGMENTOS5; i++)
            if (!s->fragmentos[i].coletado && perto5(j, s->fragmentos[i].x, s->fragmentos[i].y, RAIO5))
                return 1;
        if (perto5(j, TAD5_X, TAD5_Y, RAIO5 + 30))
            return 1;
    }
    return 0;
}

// estacoes que ainda nao foram colocadas no painel, na ordem embaralhada da lista
int restantes5(Sala5 *s, int rest[])
{
    int i, k, n = 0;
    for (i = 0; i < TOTAL_ESTACOES5; i++)
    {
        int est = ORDEM_LISTA5[i], usada = 0;
        for (k = 0; k < s->qtdPainel; k++)
            if (s->ordemPainel[k] == est)
                usada = 1;
        if (!usada)
            rest[n++] = est;
    }
    return n;
}

// ESPACO no painel: coloca a estacao escolhida na proxima etapa
void colocarEtapa5(Sala5 *s)
{
    int rest[TOTAL_ESTACOES5], n, i, certo = 1;
    n = restantes5(s, rest);
    if (n == 0)
        return;
    if (s->cursorPainel >= n)
        s->cursorPainel = n - 1;
    s->ordemPainel[s->qtdPainel++] = rest[s->cursorPainel];
    s->cursorPainel = 0;

    if (s->qtdPainel == TOTAL_ESTACOES5)
    {
        for (i = 0; i < TOTAL_ESTACOES5; i++)
            if (s->ordemPainel[i] != i)
                certo = 0; // a ordem certa e 0, 1, 2

        if (certo)
        {
            s->linhaLigada = 1;
            mostrar5(s, "A linha voltou a funcionar", TXT_DESTINO5, ESTADO5_FABRICA);
            s->iniciarAoFechar = ESTADO5_BOMBARDEIO;
        }
        else
        {
            s->aviso = "Ordem errada. Releia as fichas: o que RECEBE o material vem antes do que ENVIA o produto.";
            s->erroTempo = MSG5_TEMPO;
            limparPainel5(s); // sem perder vida: so recomeca o painel
        }
    }
}

void tirarEtapa5(Sala5 *s)
{
    if (s->qtdPainel > 0)
    {
        s->qtdPainel--;
        s->ordemPainel[s->qtdPainel] = -1;
        s->cursorPainel = 0;
    }
}

// escreve "X=A K=M B=N " com os pares do fragmento f
void textoFragmento5(int f, char *saida)
{
    int k, n = 0;
    for (k = INI_FRAG5[f]; k < FIM_FRAG5[f]; k++)
    {
        saida[n++] = CIFRA5[k];
        saida[n++] = '=';
        saida[n++] = CLARA5[k];
        saida[n++] = ' ';
    }
    saida[n] = '\0';
}

// monta o texto da chave so com os pares dos fragmentos ja coletados
void montarChave5(Sala5 *s, char *saida)
{
    int f, k, n = 0;
    saida[0] = '\0';
    for (f = 0; f < TOTAL_FRAGMENTOS5; f++)
    {
        if (!s->fragmentos[f].coletado)
            continue;
        for (k = INI_FRAG5[f]; k < FIM_FRAG5[f]; k++)
        {
            saida[n++] = CIFRA5[k];
            saida[n++] = '=';
            saida[n++] = CLARA5[k];
            saida[n++] = ' ';
        }
    }
    saida[n] = '\0';
}

// ESPACO na decifracao: confere a letra da posicao atual
void confirmarLetra5(Sala5 *s, Jogador *j)
{
    if ('A' + s->letra == MENSAGEM5[s->pos])
    {
        s->pos++;
        if (MENSAGEM5[s->pos] == ' ')
            s->pos++; // pula o espaco entre palavras
        s->letra = 0;
        if (MENSAGEM5[s->pos] == '\0')
        {
            j->alicate = 1;
            s->estado = ESTADO5_CARD;
        }
    }
    else
    {
        s->aviso = "Troca errada. Confira a chave e tente de novo (sem perder vida).";
        s->erroTempo = MSG5_TEMPO;
    }
}

// chamada UMA vez a cada ESPACO
void interagirSala5(Sala5 *s, Jogador *j)
{
    int i;
    if (s->estado == ESTADO5_FABRICA)
    {
        i = estacaoPerto5(j, s);
        if (i != -1)
        {
            // le a ficha da estacao (nao perde vida, nao importa a ordem)
            if (!s->estacoes[i].lida)
            {
                s->estacoes[i].lida = 1;
                s->lidas++;
                s->semProgresso = 0;
                if (s->lidas == TOTAL_ESTACOES5)
                    s->avisoPainel = 1;
            }
            mostrar5(s, TITULO_EST5[i], TXT_EST5[i], ESTADO5_FABRICA);
        }
        else if (perto5(j, PAINEL5_X, PAINEL5_Y, RAIO5))
        {
            if (s->lidas < TOTAL_ESTACOES5)
            {
                snprintf(s->buffer, sizeof(s->buffer),
                         "O painel só funciona se você souber o que cada estação faz. Leia as fichas das estações antes. Faltam %d.",
                         TOTAL_ESTACOES5 - s->lidas);
                s->aviso = s->buffer;
                s->erroTempo = MSG5_TEMPO;
            }
            else
            {
                limparPainel5(s);
                s->estado = ESTADO5_PAINEL;
            }
        }
    }
    else if (s->estado == ESTADO5_LENDO)
    {
        s->reiniciou = 0;
        if (s->iniciarAoFechar >= 0)
        {
            i = s->iniciarAoFechar;
            s->iniciarAoFechar = -1;
            iniciarFase5(s, j, i);
        }
        else
        {
            s->estado = s->depois;
            if (s->avisoPainel)
            {
                s->avisoPainel = 0;
                s->aviso = "Você leu as 3 fichas. Agora vá ao PAINEL DE CONTROLE (ele está piscando) e aperte ESPAÇO.";
                s->erroTempo = MSG5_TEMPO;
            }
        }
    }
    else if (s->estado == ESTADO5_PAINEL)
    {
        colocarEtapa5(s);
    }
    else if (s->estado == ESTADO5_BOMBARDEIO)
    {
        if (perto5(j, ALCAPAO5_X, ALCAPAO5_Y, RAIO5 + 20))
            iniciarFase5(s, j, ESTADO5_SUBSOLO);
    }
    else if (s->estado == ESTADO5_SUBSOLO)
    {
        for (i = 0; i < TOTAL_FRAGMENTOS5; i++)
        {
            Fragmento5 *f = &s->fragmentos[i];
            if (!f->coletado && perto5(j, f->x, f->y, RAIO5))
            {
                f->coletado = 1;
                s->coletados++;
                s->semProgresso = 0;
                textoFragmento5(i, s->pares);
                snprintf(s->buffer, sizeof(s->buffer),
                         "Pedaço %d de %d da chave. Cada par mostra uma letra do código e a letra verdadeira dela: %s. Todos os pedaços ficam na tela de decifrar.",
                         s->coletados, TOTAL_FRAGMENTOS5, s->pares);
                mostrar5(s, "Fragmento da chave", s->buffer, ESTADO5_SUBSOLO);
                return;
            }
        }
        if (perto5(j, TAD5_X, TAD5_Y, RAIO5 + 30))
        {
            if (s->coletados < TOTAL_FRAGMENTOS5)
            {
                s->aviso = "Tadeusz: ainda falta parte da chave. Procure pela sala.";
                s->erroTempo = MSG5_TEMPO;
            }
            else
            {
                s->estado = ESTADO5_CIFRA;
            }
        }
    }
    else if (s->estado == ESTADO5_CIFRA)
    {
        confirmarLetra5(s, j);
    }
    else if (s->estado == ESTADO5_CARD)
    {
        if (s->vidasPerdidas == 0)
            j->pontos++; // 1 ponto se nao perdeu vida na sala
        s->tempoPorta = 0;
        s->estado = ESTADO5_PORTA;
    }
}

void teclasSala5(Sala5 *s, Jogador *j, int tecla)
{
    int cima = (tecla == ALLEGRO_KEY_UP || tecla == ALLEGRO_KEY_W);
    int baixo = (tecla == ALLEGRO_KEY_DOWN || tecla == ALLEGRO_KEY_S);

    if (tecla == ALLEGRO_KEY_SPACE)
        interagirSala5(s, j);

    if (s->estado == ESTADO5_PAINEL)
    {
        int rest[TOTAL_ESTACOES5];
        int n = restantes5(s, rest);
        if (cima && n > 0)
            s->cursorPainel = (s->cursorPainel + n - 1) % n;
        if (baixo && n > 0)
            s->cursorPainel = (s->cursorPainel + 1) % n;
        if (tecla == ALLEGRO_KEY_BACKSPACE)
            tirarEtapa5(s);
        if (tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO5_FABRICA;
    }
    else if (s->estado == ESTADO5_CIFRA)
    {
        if (cima)
            s->letra = (s->letra + 1) % 26;
        if (baixo)
            s->letra = (s->letra + 25) % 26;
        if (tecla == ALLEGRO_KEY_Q)
            s->estado = ESTADO5_SUBSOLO;
    }
}

// desenho

void desenharMarcador5(Sala5 *s, float x, float y, ALLEGRO_COLOR cor)
{
    float raio = 6 + ((s->tempo / 15) % 2) * 2;
    al_draw_filled_circle(x, y, raio, cor);
    al_draw_circle(x, y, raio + 4, cor, 1);
}

void desenharObjetos5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    int i, proxima = -1;
    ALLEGRO_COLOR verde = al_map_rgb(120, 170, 100);
    ALLEGRO_COLOR dourado = al_map_rgb(240, 210, 120);
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    int dica = (s->semProgresso >= DICA5) && ((s->tempo / 20) % 2 == 0);

    if (s->estado == ESTADO5_CIFRA || s->estado == ESTADO5_CARD ||
        s->estado == ESTADO5_PORTA || s->estado == ESTADO5_CONCLUIDA)
        return;

    if (s->checkpoint == ESTADO5_FABRICA)
    {
        for (i = TOTAL_ESTACOES5 - 1; i >= 0; i--)
            if (!s->estacoes[i].lida)
                proxima = i; // primeira ficha ainda nao lida

        for (i = 0; i < TOTAL_ESTACOES5; i++)
        {
            Estacao5 *e = &s->estacoes[i];
            if (e->lida)
                desenharMarcador5(s, e->x, e->y - 110, verde);
            else if (i == proxima && dica)
                desenharMarcador5(s, e->x, e->y - 110, dourado);
            else
                desenharMarcador5(s, e->x, e->y - 110, bege);
        }
        // painel de controle: pisca em dourado quando as 3 fichas ja foram lidas
        desenharMarcador5(s, PAINEL5_X, PAINEL5_Y - 110, (s->lidas == TOTAL_ESTACOES5) ? dourado : bege);
        al_draw_text(fonte, bege, PAINEL5_X, PAINEL5_Y - 150, ALLEGRO_ALIGN_CENTER, "PAINEL");
    }
    else if (s->checkpoint == ESTADO5_BOMBARDEIO)
    {
        desenharMarcador5(s, ALCAPAO5_X, ALCAPAO5_Y - 20, dourado);
        al_draw_text(fonte, bege, ALCAPAO5_X, ALCAPAO5_Y - 60, ALLEGRO_ALIGN_CENTER, "ALÇAPÃO");
    }
    else if (s->checkpoint == ESTADO5_SUBSOLO)
    {
        for (i = 0; i < TOTAL_FRAGMENTOS5; i++)
            if (!s->fragmentos[i].coletado)
                desenharMarcador5(s, s->fragmentos[i].x, s->fragmentos[i].y - 20,
                                  (dica && i == 0) ? dourado : bege);
        desenharMarcador5(s, TAD5_X, TAD5_Y - DESENHO_ALT - 20,
                          (s->coletados == TOTAL_FRAGMENTOS5) ? dourado : bege);
    }
}

void desenharBombardeio5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    int i;
    if (s->checkpoint != ESTADO5_BOMBARDEIO)
        return;
    if (s->estado != ESTADO5_BOMBARDEIO && s->estado != ESTADO5_LENDO)
        return;

    // luz da fabrica falhando: escurece e clareia (o vermelho fica so para o dano)
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                             al_map_rgba(0, 0, 0, 60 + ((s->tempo / 10) % 3) * 25));

    for (i = 0; i < TOTAL_ESCOMBROS5; i++)
    {
        Escombro5 *e = &s->escombros[i];
        float t = (e->y + 40) / (e->alvoY + 40); // 0 = no topo, 1 = chegando no chao
        if (t < 0)
            t = 0;
        if (t > 1)
            t = 1;

        // a sombra cresce conforme o destroco se aproxima
        al_draw_filled_circle(e->alvoX, e->alvoY, 8 + 22 * t, al_map_rgba(0, 0, 0, 110));
        al_draw_circle(e->alvoX, e->alvoY, 8 + 22 * t, al_map_rgba(240, 210, 120, 150), 1);

        // destroco com rastro de poeira
        al_draw_line(e->alvoX, e->y - 55, e->alvoX, e->y - 14, al_map_rgba(150, 140, 130, 120), 3);
        al_draw_filled_rectangle(e->alvoX - 14, e->y - 14, e->alvoX + 14, e->y + 14, al_map_rgb(95, 90, 85));
        al_draw_filled_rectangle(e->alvoX - 14, e->y + 6, e->alvoX + 14, e->y + 14, al_map_rgb(60, 56, 52));

        // poeira do impacto
        if (s->poeiras[i].tempo > 0)
        {
            float raio = 10 + (POEIRA5_DURACAO - s->poeiras[i].tempo) * 2;
            al_draw_filled_circle(s->poeiras[i].x, s->poeiras[i].y, raio,
                                  al_map_rgba(140, 130, 120, s->poeiras[i].tempo * 8));
        }
    }

    if (s->estado == ESTADO5_BOMBARDEIO && (s->tempo / 20) % 2 == 0)
        al_draw_text(fonte, al_map_rgb(200, 60, 50), LARGURA_TELA / 2, 182, ALLEGRO_ALIGN_CENTER,
                     "ALERTA AÉREO - SIRENE");
}

void desenharCapataz5(Sala5 *s, Imagens5 *im, ALLEGRO_FONT *fonte)
{
    int olhando = (s->cicloCapataz >= CAP5_OLHAR);
    int frame = olhando ? 1 : 0;

    if (s->checkpoint != ESTADO5_FABRICA)
        return;
    if (s->estado != ESTADO5_FABRICA && s->estado != ESTADO5_LENDO && s->estado != ESTADO5_PAINEL)
        return;

    al_draw_scaled_bitmap(im->capataz, frame * FRAME_LARG, 0, FRAME_LARG, FRAME_ALT,
                          CAP5_X - DESENHO_LARG / 2, CAP5_Y - DESENHO_ALT,
                          DESENHO_LARG, DESENHO_ALT, 0);
    if (s->cicloCapataz >= CAP5_AVISO && s->estado == ESTADO5_FABRICA)
    {
        al_draw_text(fonte, olhando ? al_map_rgb(200, 60, 50) : al_map_rgb(240, 210, 120),
                     CAP5_X, CAP5_Y - DESENHO_ALT - 30, ALLEGRO_ALIGN_CENTER, "SEGURE [SHIFT]");
    }
}

void desenharIcone5(Jogador *j, Sala5 *s, ALLEGRO_FONT *fonte)
{
    float x, y;
    if (s->estado == ESTADO5_LENDO || s->estado == ESTADO5_CIFRA || s->estado == ESTADO5_PAINEL ||
        s->estado == ESTADO5_CARD || s->estado == ESTADO5_PORTA || s->estado == ESTADO5_CONCLUIDA)
        return;
    if (!pertoDeAlgo5(j, s) || (s->tempo / 30) % 2 != 0)
        return;
    x = j->x;
    y = j->y - DESENHO_ALT - 40;
    al_draw_filled_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(20, 20, 20));
    al_draw_rectangle(x - 45, y, x + 45, y + 28, al_map_rgb(230, 230, 230), 2);
    al_draw_text(fonte, al_map_rgb(230, 230, 230), x, y + 4, ALLEGRO_ALIGN_CENTER, "ESPAÇO");
}

// cartao de progresso + banner com o objetivo da fase
void desenharProgresso5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    const char *banner = "";

    al_draw_filled_rounded_rectangle(520, 104, 760, 136, 8, 8, al_map_rgba(9, 12, 16, 220));
    al_draw_rounded_rectangle(520, 104, 760, 136, 8, 8, al_map_rgba(210, 190, 150, 150), 1);

    if (s->estado == ESTADO5_CIFRA)
    {
        al_draw_text(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "DECIFRE");
    }
    else if (s->estado == ESTADO5_CARD || s->estado == ESTADO5_PORTA || s->estado == ESTADO5_CONCLUIDA)
    {
        al_draw_text(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "CONCLUÍDO");
    }
    else if (s->checkpoint == ESTADO5_FABRICA)
    {
        if (s->lidas < TOTAL_ESTACOES5)
        {
            al_draw_textf(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "FICHAS %d/%d", s->lidas, TOTAL_ESTACOES5);
            banner = "Leia as 3 fichas das estações: chegue perto e aperte ESPAÇO.";
        }
        else
        {
            al_draw_text(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "PAINEL");
            banner = "Vá ao PAINEL DE CONTROLE (ESPAÇO) e religue a linha na ordem certa.";
        }
    }
    else if (s->checkpoint == ESTADO5_BOMBARDEIO)
    {
        al_draw_text(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "CORRA!");
        banner = "Fuja das sombras (ali caem destroços) e chegue ao alçapão, à direita.";
    }
    else
    {
        al_draw_textf(fonte, bege, 640, 112, ALLEGRO_ALIGN_CENTER, "FRAGMENTOS %d/%d", s->coletados, TOTAL_FRAGMENTOS5);
        banner = "Ache os 3 pedaços da chave e fale com o Tadeusz.";
    }

    if (banner[0] != '\0')
    {
        al_draw_filled_rounded_rectangle(140, 142, 1140, 172, 8, 8, al_map_rgba(9, 12, 16, 200));
        al_draw_text(fonte, bege, 640, 148, ALLEGRO_ALIGN_CENTER, banner);
    }
}

// painel de leitura: introducao, fichas e fragmentos
void desenharPainel5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado != ESTADO5_LENDO)
        return;
    al_draw_filled_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12, al_map_rgba(9, 12, 16, 235));
    al_draw_rounded_rectangle(80, 450, LARGURA_TELA - 80, 695, 12, 12, al_map_rgba(210, 190, 150, 170), 1);
    al_draw_text(fonte, al_map_rgb(210, 190, 150), 105, 467, 0, s->tituloAtivo);
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), 105, 505, LARGURA_TELA - 210, 26, 0,
                           s->textoAtivo);
    if (s->reiniciou)
        al_draw_text(fonte, al_map_rgb(200, 60, 50), 105, 668, 0, "Suas vidas acabaram. Esta fase recomeçou.");
    al_draw_text(fonte, al_map_rgb(150, 145, 135), LARGURA_TELA - 105, 668, ALLEGRO_ALIGN_RIGHT,
                 "[ESPAÇO] continuar");
}

void desenharAviso5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    if (s->erroTempo <= 0 || s->estado == ESTADO5_CIFRA ||
        s->estado == ESTADO5_LENDO || s->estado == ESTADO5_PAINEL)
        return;
    al_draw_filled_rounded_rectangle(150, 600, 1130, 690, 10, 10, al_map_rgba(9, 12, 16, 235));
    al_draw_rounded_rectangle(150, 600, 1130, 690, 10, 10, al_map_rgba(210, 190, 150, 170), 1);
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), 640, 615, 940, 24, ALLEGRO_ALIGN_CENTER, s->aviso);
}

// painel de controle: o jogador escolhe a ordem da producao usando as fichas
void desenharPainelOrdem5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    int i, n, rest[TOTAL_ESTACOES5];
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(210, 190, 150);
    ALLEGRO_COLOR cinza = al_map_rgb(150, 145, 135);

    if (s->estado != ESTADO5_PAINEL)
        return;
    n = restantes5(s, rest);

    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rounded_rectangle(100, 130, 1180, 660, 12, 12, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(100, 130, 1180, 660, 12, 12, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte, dourado, 130, 148, 0, "PAINEL DE CONTROLE DA LINHA");
    al_draw_multiline_text(fonte, bege, 130, 182, 1020, 26, 0,
                           "Religue a linha na ordem do material: da etapa que RECEBE até a que ENVIA. Use o que você leu nas 3 fichas.");

    for (i = 0; i < TOTAL_ESTACOES5; i++)
    {
        float x = 130 + i * 340;
        al_draw_filled_rounded_rectangle(x, 260, x + 320, 330, 8, 8, al_map_rgb(48, 38, 26));
        al_draw_rounded_rectangle(x, 260, x + 320, 330, 8, 8, dourado, 1);
        al_draw_textf(fonte, dourado, x + 12, 268, 0, "%dª etapa", i + 1);
        if (s->ordemPainel[i] != -1)
            al_draw_text(fonte, bege, x + 12, 298, 0, NOME_EST5[s->ordemPainel[i]]);
    }

    al_draw_text(fonte, dourado, 130, 360, 0, "Estações que faltam:");
    for (i = 0; i < n; i++)
    {
        float y = 395 + i * 42;
        if (i == s->cursorPainel)
        {
            al_draw_filled_rounded_rectangle(130, y - 6, 1150, y + 30, 6, 6, al_map_rgb(70, 58, 38));
            al_draw_rounded_rectangle(130, y - 6, 1150, y + 30, 6, 6, dourado, 1);
        }
        al_draw_text(fonte, bege, 150, y + 2, 0, NOME_EST5[rest[i]]);
    }

    if (s->erroTempo > 0)
        al_draw_multiline_text(fonte, al_map_rgb(200, 60, 50), 640, 545, 1000, 24, ALLEGRO_ALIGN_CENTER, s->aviso);
    al_draw_text(fonte, cinza, 640, 620, ALLEGRO_ALIGN_CENTER,
                 "SETAS escolhem | [ESPAÇO] coloca | [BACKSPACE] tira | [Q] fecha");
}

void desenharCifra5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    char linha[40];
    char marca[40];
    char chave[48];
    int i;
    ALLEGRO_COLOR bege = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(210, 190, 150);

    if (s->estado != ESTADO5_CIFRA)
        return;
    montarChave5(s, chave);

    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rounded_rectangle(140, 130, 1140, 625, 12, 12, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(140, 130, 1140, 625, 12, 12, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonte, dourado, 170, 148, 0, "MENSAGEM DA RESISTÊNCIA");
    al_draw_multiline_text(fonte, bege, 170, 185, 940, 26, 0, TXT_CIFRA5);

    al_draw_text(fonte, bege, 640, 290, ALLEGRO_ALIGN_CENTER, MENSAGEM_CIFRADA5);

    // linha de baixo: letras ja acertadas, a letra escolhida agora e "_" nas que faltam
    for (i = 0; MENSAGEM5[i] != '\0'; i++)
    {
        if (MENSAGEM5[i] == ' ')
            linha[i] = ' ';
        else if (i < s->pos)
            linha[i] = MENSAGEM5[i];
        else if (i == s->pos)
            linha[i] = 'A' + s->letra;
        else
            linha[i] = '_';
        marca[i] = (i == s->pos) ? '^' : ' ';
    }
    linha[i] = '\0';
    marca[i] = '\0';
    al_draw_text(fonte, al_map_rgb(240, 210, 120), 640, 325, ALLEGRO_ALIGN_CENTER, linha);
    al_draw_text(fonte, al_map_rgb(240, 210, 120), 640, 352, ALLEGRO_ALIGN_CENTER, marca);

    al_draw_textf(fonte, bege, 640, 400, ALLEGRO_ALIGN_CENTER,
                  "Letra do código: %c   Procure na chave: qual letra verdadeira ela vale?",
                  MENSAGEM_CIFRADA5[s->pos]);

    al_draw_text(fonte, dourado, 170, 450, 0, "CHAVE (código=letra verdadeira):");
    al_draw_text(fonte, bege, 170, 485, 0, chave);

    if (s->erroTempo > 0)
        al_draw_text(fonte, al_map_rgb(200, 60, 50), 640, 540, ALLEGRO_ALIGN_CENTER, s->aviso);
    al_draw_text(fonte, al_map_rgb(150, 145, 135), 640, 585, ALLEGRO_ALIGN_CENTER,
                 "SETAS cima/baixo trocam a letra | [ESPAÇO] confirma | [Q] fecha");
}

void desenharCard5(Sala5 *s, ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonteTitulo)
{
    if (s->estado != ESTADO5_CARD)
        return;
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, 170));
    al_draw_filled_rounded_rectangle(250, 130, 1030, 590, 14, 14, al_map_rgba(9, 12, 16, 245));
    al_draw_rounded_rectangle(250, 130, 1030, 590, 14, 14, al_map_rgba(210, 190, 150, 200), 2);
    al_draw_text(fonteTitulo, al_map_rgb(190, 45, 37), LARGURA_TELA / 2, 155, ALLEGRO_ALIGN_CENTER, "VOCÊ SABIA?");
    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, 230, 680, 28,
                           ALLEGRO_ALIGN_CENTER, CARD_TEXTO5);
    al_draw_textf(fonte, al_map_rgb(240, 210, 120), LARGURA_TELA / 2, 420, ALLEGRO_ALIGN_CENTER,
                  "Mensagem decifrada: %s", MENSAGEM5);
    al_draw_text(fonte, al_map_rgb(210, 190, 150), LARGURA_TELA / 2, 460, ALLEGRO_ALIGN_CENTER,
                 "Tadeusz entregou o Alicate.");
    al_draw_text(fonte, al_map_rgb(150, 145, 135), LARGURA_TELA / 2, 540, ALLEGRO_ALIGN_CENTER,
                 "[ESPAÇO] continuar");
}

void desenharTransicao5(Sala5 *s, ALLEGRO_FONT *fonte)
{
    if (s->estado == ESTADO5_PORTA)
    {
        int alfa = s->tempoPorta * 255 / PORTA5_DURACAO;
        if (alfa > 255)
            alfa = 255;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, alfa));
    }
    else if (s->estado == ESTADO5_CONCLUIDA)
    {
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgb(0, 0, 0));
        al_draw_text(fonte, al_map_rgb(238, 224, 196), LARGURA_TELA / 2, ALTURA_TELA / 2,
                     ALLEGRO_ALIGN_CENTER, "SALA 6 - em construção");
    }
    else if (s->tempo < FADE5_ENTRADA)
    {
        int alfa = 255 - s->tempo * 255 / FADE5_ENTRADA;
        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA, al_map_rgba(0, 0, 0, alfa));
    }
}

void desenharSala5(Sala5 *s, Jogador *j, Imagens5 *im, ALLEGRO_BITMAP *spritesheet,
                   ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonteTitulo, ALLEGRO_FONT *fonteDescricao)
{
    if (s->subsolo)
        desenharCenario(im->subsolo);
    else
        desenharCenario(im->fabrica);

    desenharObjetos5(s, fonte);
    desenharCapataz5(s, im, fonte);
    desenharBombardeio5(s, fonte);
    desenharJogador(j, spritesheet);
    desenharIcone5(j, s, fonte);
    desenharHUD(j, fonte);
    desenharProgresso5(s, fonte);
    desenharPainel5(s, fonte);
    desenharAviso5(s, fonte);
    desenharIdentidade(fonteTitulo, fonteDescricao);
    desenharPainelOrdem5(s, fonte);
    desenharCifra5(s, fonte);
    desenharCard5(s, fonte, fonteTitulo);
    desenharTransicao5(s, fonte);
    desenharFlash(j); // flash vermelho ao perder vida
}

// fim da sala 5 - completa e testada, nao mexer no codigo.

// inicio da sala 6 - entrada, movimento e desenho

typedef struct
{
    int x;
    const char *titulo;
    const char *instrucao;
    const char *cartoes[3];
    int resposta[2];
} Estacao6;

static const Estacao6 ESTACOES6[TOTAL_ESTACOES_SALA6] = {
    {
        MURAL6_X,
        "MURAL DE AVISOS",
        "Escolha a promessa do cartaz.\n"
        "Depois, escolha o registro que a contradiz.",
        {
            "A - Leis de Nuremberg\n"
            "Os judeus alemães perderam o direito à cidadania plena.",
            "B - Cartaz do regime\n"
            "Os mesmos direitos estão garantidos a todos.",
            "C - Congresso do partido\n"
            "Desfiles e discursos transmitiam uma imagem de força e união."
        },
        {1, 0}
    },
    {
        275,
        "MESA DE MAPAS",
        "Escolha o registro de um bombardeio urbano.\n"
        "Depois, escolha o impacto desse ataque sobre os moradores.",
        {
            "A - Relato reconstituído de uma moradora\n"
            "Após o ataque, a família deixou a casa danificada e buscou abrigo.",
            "B - Relatório militar\n"
            "O ataque danificou instalações de transporte de suprimentos.",
            "C - Boletim da cidade\n"
            "O bombardeio atingiu bairros residenciais e áreas de transporte."
        },
        {2, 0}
    },
    {
        430,
        "ARQUIVO FERROVIÁRIO",
        "Reconstrua o percurso das deportações do gueto de Varsóvia.\n"
        "Escolha primeiro a origem e depois o destino.",
        {
            "A - Registro sobre Chełmno\n"
            "O centro já recebia pessoas deportadas em dezembro de 1941.",
            "B - Registro de destino\n"
            "Treblinka recebeu transportes de judeus do gueto de Varsóvia.",
            "C - Registro de embarque\n"
            "As deportações em massa do gueto de Varsóvia começaram em julho de 1942."
        },
        {2, 1}
    },
    {
        540,
        "ARMÁRIO DE REGISTROS",
        "Escolha a ficha que registra a pessoa por número.\n"
        "Depois, escolha o relato sobre o que ela sabia do procedimento.",
        {
            "A - Relato reconstituído\n"
            "Fui levado para o procedimento sem saber o que fariam comigo.",
            "B - Ficha administrativa\n"
            "Pessoa identificada por número e encaminhada ao bloco médico.",
            "C - Relatório de investigação\n"
            "Documentos e depoimentos foram reunidos após a guerra."
        },
        {1, 0}
    },
    {
        690,
        "BANCADA DE MANUTENÇÃO",
        "1. Escolha a mensagem decifrada.\n"
        "2. Escolha como identificar o portão.",
        {
            "A - Registro de turnos\n"
            "A troca de turno foi anotada para o início da manhã.",
            "B - Orientação da resistência\n"
            "Observe as placas dos portões e conte os lados do símbolo.",
            "C - Mensagem decifrada\n"
            "AMANHECER NO PORTÃO."
        },
        {2, 1}
    }
};

void iniciarSala6(Jogador *j)
{
    j->sala = 6;
    j->x = INICIO6_X;
    j->y = INICIO6_Y;
    j->vidas = 3;
    j->direcao = 0;
    j->frame = 0;
    j->contador = 0;
    j->furtivo = 0;
    j->flash = 0;
}

void moverJogadorSala6(Jogador *j, ALLEGRO_KEYBOARD_STATE *teclado)
{
    moverJogador(j, teclado);

    if (j->x < LIMITE6_ESQ)
        j->x = LIMITE6_ESQ;
    if (j->x > LIMITE6_DIR)
        j->x = LIMITE6_DIR;
    if (j->y < LIMITE6_CIMA)
        j->y = LIMITE6_CIMA;
    if (j->y > LIMITE6_BAIXO)
        j->y = LIMITE6_BAIXO;
}

void desenharBilheteSala6(ALLEGRO_FONT *fonte, ALLEGRO_FONT *fonteTitulo)
{
    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                             al_map_rgba(0, 0, 0, 170));
    al_draw_filled_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                                     al_map_rgb(9, 12, 16));
    al_draw_rounded_rectangle(250, 170, 1030, 540, 14, 14,
                              al_map_rgb(210, 190, 150), 2);

    al_draw_text(fonteTitulo, al_map_rgb(190, 45, 37),
                 LARGURA_TELA / 2, 195, ALLEGRO_ALIGN_CENTER,
                 "BILHETE DA RESISTÊNCIA");

    al_draw_multiline_text(fonte, al_map_rgb(238, 224, 196),
                           LARGURA_TELA / 2, 275, 680, 28,
                           ALLEGRO_ALIGN_CENTER,
                           "Ao amanhecer, procure o portão\n"
                           "marcado com três lados.");

    al_draw_text(fonte, al_map_rgb(210, 190, 150),
                 LARGURA_TELA / 2, 495, ALLEGRO_ALIGN_CENTER,
                 "[ESPAÇO] Fechar");
}

void desenharSala6(Jogador *j, ALLEGRO_BITMAP *fundo,
                   ALLEGRO_BITMAP *spritesheet, ALLEGRO_FONT *fonte,
                   ALLEGRO_FONT *fonteTitulo, ALLEGRO_FONT *fonteDescricao,
                   int muralAberto, int cartaoSelecionado,
                   const int escolhas[], int totalEscolhas,
                   int estacoesConcluidas, const char *aviso)
{
    desenharCenario(fundo);
    desenharJogador(j, spritesheet);
    desenharHUD(j, fonte);
    desenharIdentidade(fonteTitulo, fonteDescricao);
    if (muralAberto && estacoesConcluidas < TOTAL_ESTACOES_SALA6)
    {
        const Estacao6 *estacao = &ESTACOES6[estacoesConcluidas];
        ALLEGRO_COLOR texto = al_map_rgb(238, 224, 196);

        al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                                 al_map_rgba(0, 0, 0, 170));
        al_draw_filled_rounded_rectangle(190, 140, 1090, 650, 14, 14,
                                         al_map_rgb(9, 12, 16));
        al_draw_rounded_rectangle(190, 140, 1090, 650, 14, 14,
                                  al_map_rgb(210, 190, 150), 2);

        ALLEGRO_COLOR destaque = al_map_rgb(240, 210, 120);

        al_draw_text(fonteTitulo, al_map_rgb(190, 45, 37),
                     LARGURA_TELA / 2, 155, ALLEGRO_ALIGN_CENTER,
                     estacao->titulo);

        al_draw_multiline_text(fonte, texto, LARGURA_TELA / 2, 210,
                               810, 24, ALLEGRO_ALIGN_CENTER,
                               estacao->instrucao);

        for (int i = 0; i < 3; i++)
        {
            int y = 272 + i * 78;
            ALLEGRO_COLOR cor = i == cartaoSelecionado ? destaque : texto;

            if (i == cartaoSelecionado)
            {
                al_draw_rounded_rectangle(215, y - 7, 1065, y + 61,
                                          6, 6, destaque, 2);
            }

            al_draw_multiline_text(fonte, cor, LARGURA_TELA / 2, y,
                                   810, 24, ALLEGRO_ALIGN_CENTER,
                                   estacao->cartoes[i]);
        }

        char primeira = totalEscolhas >= 1 ? 'A' + escolhas[0] : '_';
        char segunda = totalEscolhas >= 2 ? 'A' + escolhas[1] : '_';

        al_draw_textf(fonte, destaque, LARGURA_TELA / 2, 510,
                      ALLEGRO_ALIGN_CENTER, "Ordem escolhida: %c > %c",
                      primeira, segunda);

        al_draw_text(fonte, texto, LARGURA_TELA / 2, 540,
                     ALLEGRO_ALIGN_CENTER,
                     totalEscolhas == 2
                         ? "[ESPAÇO] Confirmar | [BACKSPACE] Retirar"
                         : "[↑/↓] Selecionar | [ESPAÇO] Escolher | [BACKSPACE] Retirar");

        if (aviso != NULL)
        {
            al_draw_text(fonte, al_map_rgb(255, 150, 130),
                         LARGURA_TELA / 2, 570, ALLEGRO_ALIGN_CENTER, aviso);
        }
    }
    else if (estacoesConcluidas < TOTAL_ESTACOES_SALA6 &&
             perto5(j, ESTACOES6[estacoesConcluidas].x,
                    MURAL6_Y, MURAL6_RAIO))
    {
        al_draw_text(fonte, al_map_rgb(240, 210, 120),
                     j->x, j->y + 10, ALLEGRO_ALIGN_CENTER,
                     "[ESPAÇO] Examinar");
    }

    if (!muralAberto && aviso != NULL)
    {
        al_draw_text(fonte, al_map_rgb(238, 224, 196),
                     LARGURA_TELA / 2, 104, ALLEGRO_ALIGN_CENTER, aviso);
    }
}

static void desenharSinteseFinal6(int pagina, ALLEGRO_FONT *fonte,
                                  ALLEGRO_FONT *fonteTitulo)
{
    static const char *const titulos[FINAL6_TOTAL_CARDS] = {
        "Linha do tempo",
        "Julgamentos de Nuremberg",
        "Direitos humanos",
        "O que fazemos com essa memória?"
    };
    static const char *const textos[FINAL6_TOTAL_CARDS] = {
        "Em 1935, as Leis de Nuremberg institucionalizaram a exclusão "
        "dos judeus na Alemanha nazista. Durante a guerra, a perseguição "
        "incluiu guetos, deportações e assassinatos em massa.",

        "Após a guerra, líderes nazistas foram julgados em Nuremberg. "
        "Entre as acusações estavam crimes de guerra e crimes contra "
        "a humanidade.",

        "Em 1948, a ONU adotou a Declaração Universal dos Direitos Humanos. "
        "Seu primeiro artigo afirma que todas as pessoas nascem livres "
        "e iguais em dignidade e direitos.",

        "Seis milhões de judeus foram assassinados no Holocausto. "
        "Conhecer essa história nos ajuda a reconhecer a discriminação "
        "quando ela começa. Que escolhas podemos fazer hoje para defender "
        "a dignidade de quem tem seus direitos ameaçados?"
    };
    ALLEGRO_COLOR texto = al_map_rgb(238, 224, 196);
    ALLEGRO_COLOR dourado = al_map_rgb(210, 190, 150);
    float centro = LARGURA_TELA / 2.0f;

    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                             al_map_rgba(0, 0, 0, 135));
    al_draw_filled_rounded_rectangle(220, 145, 1060, 575, 14, 14,
                                     al_map_rgb(9, 12, 16));
    al_draw_rounded_rectangle(220, 145, 1060, 575, 14, 14, dourado, 2);

    al_draw_text(fonteTitulo, al_map_rgb(190, 45, 37), centro, 173,
                 ALLEGRO_ALIGN_CENTER, "VOCÊ SABIA?");
    al_draw_text(fonte, dourado, centro, 245,
                 ALLEGRO_ALIGN_CENTER, titulos[pagina]);
    al_draw_line(510, 286, 770, 286, dourado, 1);
    al_draw_multiline_text(fonte, texto, centro, 310, 700, 28,
                           ALLEGRO_ALIGN_CENTER, textos[pagina]);

    al_draw_textf(fonte, dourado, centro, 490, ALLEGRO_ALIGN_CENTER,
                  "%d/%d", pagina + 1, FINAL6_TOTAL_CARDS);
    al_draw_text(fonte, texto, centro, 530, ALLEGRO_ALIGN_CENTER,
                 pagina < FINAL6_TOTAL_CARDS - 1
                     ? "[ESPAÇO] Continuar"
                     : "[ESPAÇO] Encerrar");
}

int main(void)
{
    ALLEGRO_DISPLAY *tela = NULL;
    ALLEGRO_EVENT_QUEUE *fila = NULL;
    ALLEGRO_TIMER *timer = NULL;
    ALLEGRO_BITMAP *fundo = NULL;
    ALLEGRO_BITMAP *spritesheet = NULL; // troca 9 matriz por apenas 1 sprite sheet
    ALLEGRO_FONT *fonte = NULL;
    ALLEGRO_FONT *fonte_titulo = NULL;
    ALLEGRO_FONT *fonte_descricao = NULL;
    ALLEGRO_AUDIO_STREAM *musica = NULL;
    ALLEGRO_SAMPLE *somPorta = NULL;
    Jogador jogador;
    Sala1 sala;
    int rodando = 1;
    int redesenhar = 1;
    int audioOk = 1;
    int portaTocada = 0;
    int quadroAbertura = 0;
    // utilizando a biblioteca allegro para pegar o estado do teclado
    ALLEGRO_KEYBOARD_STATE teclado;

    ALLEGRO_BITMAP *fundoSala2 = NULL;
    ALLEGRO_BITMAP *mapaSala2 = NULL;
    ALLEGRO_BITMAP *pinos = NULL;
    ALLEGRO_BITMAP *papeis = NULL;
    Sala2 sala2;
    int sala2Iniciada = 0;

    Imagens4 imagens4 = {0};
    Sala4 sala4;
    int sala4Iniciada = 0;
    int sala4ImagensCarregadas = 0;

    Imagens5 imagens5 = {0};
    Sala5 sala5;
    int sala5Iniciada = 0;
    int sala5ImagensCarregadas = 0;

    ALLEGRO_BITMAP *fundoSala6 = NULL;
    ALLEGRO_BITMAP *fundoFinal6 = NULL;
    int quadroFadeFinal6 = 0;
    int quadroPausaFinal6 = 0;
    int paginaFinal6 = -1;
    int quadroEncerramentoFinal6 = 0;

    int mural6Aberto = 0;
    int cartao6Selecionado = 0;
    int escolhasMural6[2] = {0};
    int totalEscolhasMural6 = 0;
    int estacoes6Concluidas = 0;
    int bilhete6Aberto = 0;
    int portao6Liberado = 0;
    const char *avisoMural6 = NULL;

    ALLEGRO_BITMAP *fundoGalpao = NULL;

    DocumentoSala3 documentosSala3[TOTAL_DOCUMENTOS_SALA3] = {
        {390, 470, 0, NULL},
        {625, 470, 0, NULL},
        {890, 470, 0, NULL},
        {450, 600, 0, NULL},
        {720, 570, 0, NULL},
        {920, 650, 0, NULL}};

    MuralSala3 muralSala3 = {0};
    muralSala3.leitura = -1;

    if (!al_init())
    {
        fprintf(stderr, "erro da funcao al_init()\n");
        return 1;
    }
    if (!al_init_image_addon())
    {
        fprintf(stderr, "erro da funcao al_init_image_addon()\n");
        return 1;
    }
    // nao guarda uma copia de cada imagem na RAM (no Windows/Direct3D isso dobra a memoria)
    al_set_new_bitmap_flags(ALLEGRO_NO_PRESERVE_TEXTURE);
    if (!al_init_primitives_addon())
    {
        fprintf(stderr, "erro da funcao al_init_primitives_addon()\n");
        return 1;
    }
    if (!al_init_font_addon())
    {
        fprintf(stderr, "erro da funcao al_init_font_addon() -> fonte\n");
        return 1;
    }
    if (!al_init_ttf_addon())
    {
        fprintf(stderr, "erro da funcao al_init_ttf_addon() -> fonte \n");
        return 1;
    }
    if (!al_install_keyboard())
    {
        fprintf(stderr, "erro da funcao al_install_keyboard()\n");
        return 1;
    }
    if (!al_install_audio() || !al_init_acodec_addon() || !al_reserve_samples(4))
    {
        fprintf(stderr, "aviso: audio indisponivel, o jogo roda sem som\n");
        audioOk = 0;
    }

    // OpenGL gasta bem menos memoria com as imagens do que o Direct3D (padrao no Windows)
    al_set_new_display_flags(ALLEGRO_OPENGL);
    tela = al_create_display(LARGURA_TELA, ALTURA_TELA);
    if (tela == NULL)
    {
        // se o computador nao tiver OpenGL, tenta com o modo padrao
        al_set_new_display_flags(0);
        tela = al_create_display(LARGURA_TELA, ALTURA_TELA);
    }
    timer = al_create_timer(1.0 / FPS);
    fila = al_create_event_queue();
    if (tela == NULL)
    {
        fprintf(stderr, "erro da funcao al_create_display()\n");
        return 1;
    }
    if (timer == NULL)
    {
        fprintf(stderr, "erro da funcao al_create_timer()\n");
        al_destroy_display(tela);
        return 1;
    }
    if (fila == NULL)
    {
        fprintf(stderr, "erro da funcao al_create_event_queue()\n");
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }
    al_set_window_title(tela, "Shift Space Run");

    fundo = al_load_bitmap("assets/sala01_fundo.png");
    if (fundo == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para o fundo\n");
        al_destroy_event_queue(fila);
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }

    // pega spritesheet do personagem e faz ele andar
    spritesheet = al_load_bitmap("sprites/prisioneiro.png");
    if (spritesheet == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para o spritesheet\n");
        al_destroy_bitmap(fundo);
        al_destroy_event_queue(fila);
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }

    fundoSala2 = al_load_bitmap(ARQ_FUNDO_SALA2);
    if (fundoSala2 == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para o fundo da sala 2 (%s)\n", ARQ_FUNDO_SALA2);
        return 1;
    }
    mapaSala2 = al_load_bitmap(ARQ_MAPA_SALA2);
    if (mapaSala2 == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para o mapa da sala 2 (%s)\n", ARQ_MAPA_SALA2);
        return 1;
    }
    pinos = al_load_bitmap(ARQ_PINOS);
    if (pinos == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para os pinos (%s)\n", ARQ_PINOS);
        return 1;
    }
    papeis = al_load_bitmap(ARQ_PAPEIS);
    if (papeis == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_bitmap() para os papeis (%s)\n", ARQ_PAPEIS);
        return 1;
    }

    // carrega a fonte do titulo
    fonte_titulo = al_load_ttf_font("fonts/hermes-1943/HERMES 1943.ttf", 40, 0);
    if (fonte_titulo == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_ttf_font() para a fonte do titulo\n");
        al_destroy_bitmap(spritesheet);
        al_destroy_bitmap(fundo);
        al_destroy_event_queue(fila);
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }

    // carrega a fonte da descricao
    fonte_descricao = al_load_ttf_font("fonts/courier_polski_1941/zai_CourierPolski1941.ttf", 18, 0);
    if (fonte_descricao == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_ttf_font() para a fonte da descricao\n");
        al_destroy_font(fonte_titulo);
        al_destroy_bitmap(spritesheet);
        al_destroy_bitmap(fundo);
        al_destroy_event_queue(fila);
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }

    // carrega a fonte usada pelo HUD (vidas e sala)
    fonte = al_load_ttf_font("fonts/courier_polski_1941/zai_CourierPolski1941.ttf", 20, 0);
    if (fonte == NULL)
    {
        fprintf(stderr, "erro da funcao al_load_ttf_font() para a fonte do HUD\n");
        al_destroy_font(fonte_descricao);
        al_destroy_font(fonte_titulo);
        al_destroy_bitmap(spritesheet);
        al_destroy_bitmap(fundo);
        al_destroy_event_queue(fila);
        al_destroy_timer(timer);
        al_destroy_display(tela);
        return 1;
    }

    if (audioOk)
    {
        musica = trocarMusica(NULL, "assets/audio/leberch-dark-628052.mp3");
    }

    al_register_event_source(fila, al_get_display_event_source(tela));
    al_register_event_source(fila, al_get_timer_event_source(timer));
    al_register_event_source(fila, al_get_keyboard_event_source());

    iniciarJogador(&jogador);
    iniciarSala1(&sala);
    iniciarSala2(&sala2);
    iniciarSala4(&sala4);
    al_start_timer(timer);

    while (rodando)
    {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, &evento);

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            rodando = 0;
        }
        if (evento.type == ALLEGRO_EVENT_KEY_DOWN)
        {
            int tecla = evento.keyboard.keycode;

            if (tecla == ALLEGRO_KEY_ESCAPE)
            {
                rodando = 0;
            }

            if (quadroAbertura >= ABERTURA_TITULO + ABERTURA_FADE)
            {
                if (jogador.sala == 1)
                {
                    if (tecla == ALLEGRO_KEY_SPACE)
                    {
                        interagir(&sala, &jogador);
                    }
                    if (tecla == ALLEGRO_KEY_LEFT || tecla == ALLEGRO_KEY_A)
                    {
                        escolherOpcao(&sala, 0); // FATO
                    }
                    if (tecla == ALLEGRO_KEY_RIGHT || tecla == ALLEGRO_KEY_D)
                    {
                        escolherOpcao(&sala, 1); // PROPAGANDA
                    }
                    if (tecla == ALLEGRO_KEY_UP || tecla == ALLEGRO_KEY_W)
                    {
                        mudarOpcaoProva(&sala, -1);
                    }
                    if (tecla == ALLEGRO_KEY_DOWN || tecla == ALLEGRO_KEY_S)
                    {
                        mudarOpcaoProva(&sala, 1);
                    }
                }
                else if (jogador.sala == 2)
                {
                    teclasSala2(&sala2, &jogador, tecla);
                }
                else if (jogador.sala == 3)
                {
                    teclasSala3(documentosSala3, &muralSala3, &jogador, tecla);
                }
                else if (jogador.sala == 4)
                {
                    teclasSala4(&sala4, &jogador, tecla);
                }
                else if (jogador.sala == 5)
                {
                    teclasSala5(&sala5, &jogador, tecla);
                }
                else if (jogador.sala == 6 && portao6Liberado)
                {
                    if (tecla == ALLEGRO_KEY_SPACE &&
                        paginaFinal6 >= 0 &&
                        paginaFinal6 < FINAL6_TOTAL_CARDS)
                    {
                        paginaFinal6++;
                    }
                }
                else if (jogador.sala == 6 && !portao6Liberado)
                {
                    if (bilhete6Aberto)
                    {
                        if (tecla == ALLEGRO_KEY_SPACE)
                            bilhete6Aberto = 0;
                    }
                    else if (!mural6Aberto &&
                             estacoes6Concluidas == TOTAL_ESTACOES_SALA6 &&
                             tecla == ALLEGRO_KEY_SPACE)
                    {
                        if (perto5(&jogador, ESTACOES6[TOTAL_ESTACOES_SALA6 - 1].x,
                                   MURAL6_Y, MURAL6_RAIO))
                        {
                            bilhete6Aberto = 1;
                            jogador.frame = 0;
                        }
                        else if (!portao6Liberado &&
                                 perto5(&jogador, PORTAO6_TRIANGULO_X,
                                        PORTAO6_Y, PORTAO6_RAIO))
                        {
                            if (jogador.alicate)
                            {
                                fundoFinal6 = al_load_bitmap(ARQ_CENA_FINAL_SALA6);
                                if (fundoFinal6 != NULL)
                                {
                                    portao6Liberado = 1;
                                    jogador.x = FINAL6_INICIO_X;
                                    jogador.y = FINAL6_Y;
                                    jogador.frame = 0;
                                    jogador.contador = 0;
                                    jogador.direcao = 3;
                                    jogador.furtivo = 0;
                                    quadroFadeFinal6 = 0;
                                    quadroPausaFinal6 = 0;
                                    paginaFinal6 = -1;
                                }
                                else
                                {
                                    fprintf(stderr, "Erro ao carregar %s\n", ARQ_CENA_FINAL_SALA6);
                                    avisoMural6 = "Não foi possível abrir a cena final.";
                                }
                            }
                            else
                            {
                                avisoMural6 = "Você precisa do alicate.";
                            }
                        }
                        else if (!portao6Liberado &&
                                 (perto5(&jogador, PORTAO6_CIRCULO_X,
                                         PORTAO6_Y, PORTAO6_RAIO) ||
                                  perto5(&jogador, PORTAO6_QUADRADO_X,
                                         PORTAO6_Y, PORTAO6_RAIO)))
                        {
                            if (perderVida(&jogador))
                            {
                                iniciarSala6(&jogador);
                                estacoes6Concluidas = 0;
                                mural6Aberto = 0;
                                bilhete6Aberto = 0;
                                portao6Liberado = 0;
                                totalEscolhasMural6 = 0;
                                cartao6Selecionado = 0;
                                avisoMural6 = "Sem vidas. A Sala 6 foi reiniciada.";
                            }
                            else
                            {
                                avisoMural6 = "Passagem incorreta. Você perdeu uma vida.";
                            }
                        }
                    }
                    else if (!mural6Aberto)
                    {
                        if (tecla == ALLEGRO_KEY_SPACE &&
                            estacoes6Concluidas < TOTAL_ESTACOES_SALA6 &&
                            perto5(&jogador, ESTACOES6[estacoes6Concluidas].x,
                                   MURAL6_Y, MURAL6_RAIO))
                        {
                            mural6Aberto = 1;
                            cartao6Selecionado = 0;
                            totalEscolhasMural6 = 0;
                            avisoMural6 = NULL;
                            jogador.frame = 0;
                        }
                    }
                    else if (tecla == ALLEGRO_KEY_UP || tecla == ALLEGRO_KEY_LEFT ||
                             tecla == ALLEGRO_KEY_W || tecla == ALLEGRO_KEY_A)
                    {
                        cartao6Selecionado = (cartao6Selecionado + 2) % 3;
                    }
                    else if (tecla == ALLEGRO_KEY_DOWN || tecla == ALLEGRO_KEY_RIGHT ||
                             tecla == ALLEGRO_KEY_S || tecla == ALLEGRO_KEY_D)
                    {
                        cartao6Selecionado = (cartao6Selecionado + 1) % 3;
                    }
                    else if (tecla == ALLEGRO_KEY_BACKSPACE)
                    {
                        if (totalEscolhasMural6 > 0)
                            totalEscolhasMural6--;
                    }
                    else if (tecla == ALLEGRO_KEY_SPACE)
                    {
                        if (totalEscolhasMural6 < 2)
                        {
                            if (totalEscolhasMural6 == 0 ||
                                escolhasMural6[0] != cartao6Selecionado)
                            {
                                escolhasMural6[totalEscolhasMural6] =
                                    cartao6Selecionado;
                                totalEscolhasMural6++;
                                avisoMural6 = NULL;
                            }
                        }
                        else
                        {
                            totalEscolhasMural6 = 0;
                            const Estacao6 *estacao = &ESTACOES6[estacoes6Concluidas];

                            if (escolhasMural6[0] == estacao->resposta[0] &&
                                escolhasMural6[1] == estacao->resposta[1])
                            {
                                estacoes6Concluidas++;
                                mural6Aberto = 0;
                                avisoMural6 = estacoes6Concluidas == TOTAL_ESTACOES_SALA6
                                    ? "5/5. Aperte Espaço na bancada para ler o bilhete."
                                    : "Estação concluída. Siga para o próximo ponto.";
                            }
                            else if (perderVida(&jogador))
                            {
                                iniciarSala6(&jogador);
                                mural6Aberto = 0;
                                estacoes6Concluidas = 0;
                                cartao6Selecionado = 0;
                                avisoMural6 = "Sem vidas. A Sala 6 foi reiniciada.";
                            }
                            else
                            {
                                avisoMural6 =
                                    "Sequência incorreta. Você perdeu uma vida.";
                            }
                        }
                    }
                }
            }
        }

        if (evento.type == ALLEGRO_EVENT_TIMER)
        {
            if (quadroAbertura < ABERTURA_TITULO + ABERTURA_FADE)
            {
                quadroAbertura++;
            }
            else if (jogador.sala == 2)
            {
                if (!sala2Iniciada)
                {
                    // primeiro tick da sala 2: posiciona o jogador
                    sala2Iniciada = 1;
                    iniciarSala2(&sala2);
                    jogador.x = 640;
                    jogador.y = 690;
                    jogador.direcao = 0;
                    jogador.frame = 0;
                }
                if (sala2.estado == ESTADO2_JOGANDO)
                {
                    al_get_keyboard_state(&teclado);
                    moverJogador(&jogador, &teclado);
                }
                else
                {
                    jogador.frame = 0;
                    if (sala2.estado == ESTADO2_MAPA)
                    {
                        // mapa aberto: as setas movem o pino em vez do personagem
                        al_get_keyboard_state(&teclado);
                        moverPino(&sala2, &teclado);
                    }
                }
                atualizarSala2(&sala2);

                // o jogo muda para a Sala 3 e posiciona o jogador no piso do galpão.
                if (sala2.estado == ESTADO2_CONCLUIDA)
                {
                    fundoGalpao = al_load_bitmap("assets/sala03_galpao.png");

                    if (fundoGalpao != NULL &&
                        carregarDocumentosSala3(documentosSala3) &&
                        carregarMiniaturasSala3(&muralSala3))
                    {

                        // Libera as imagens da Sala 2, que não serão mais utilizadas
if (papeis != NULL)
{
    al_destroy_bitmap(papeis);
    papeis = NULL;
}

if (pinos != NULL)
{
    al_destroy_bitmap(pinos);
    pinos = NULL;
}

if (mapaSala2 != NULL)
{
    al_destroy_bitmap(mapaSala2);
    mapaSala2 = NULL;
}

if (fundoSala2 != NULL)
{
    al_destroy_bitmap(fundoSala2);
    fundoSala2 = NULL;
}

                        jogador.sala = 3;
                        jogador.x = 640;
                        jogador.y = 650;
                        jogador.direcao = 0;
                        jogador.frame = 0;
                    }
                    else
                    {
                        fprintf(stderr, "Erro ao preparar a Sala 3\n");
                        rodando = 0;
                    }
                }
            }
            else if (jogador.sala == 3)
            {
                if (!muralSala3.aberto && muralSala3.leitura < 0)
                {
                    al_get_keyboard_state(&teclado);
                    moverJogador(&jogador, &teclado);

                    if (jogador.x < 315)
                        jogador.x = 315;
                    if (jogador.x > 980)
                        jogador.x = 980;
                    if (jogador.y < 415)
                        jogador.y = 415;
                }
                else
                {
                    jogador.frame = 0;
                }
            }
            else if (jogador.sala == 4)
            {
                if (!sala4Iniciada)
                {
                    sala4Iniciada = 1;

                    // libera as imagens da Sala 3, que nao serao mais usadas
                    al_destroy_bitmap(fundoGalpao);
                    fundoGalpao = NULL;
                    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
                    {
                        al_destroy_bitmap(documentosSala3[i].imagemChao);
                        documentosSala3[i].imagemChao = NULL;
                        al_destroy_bitmap(muralSala3.miniaturas[i]);
                        muralSala3.miniaturas[i] = NULL;
                    }
                    if (!carregarImagens4(&imagens4))
                    {
                        liberarImagens4(&imagens4);
                        rodando = 0;
                    }
                    else
                    {
                        sala4ImagensCarregadas = 1;
                        iniciarSala4(&sala4);
                        jogador.x = 330;
                        jogador.y = 600;
                        jogador.direcao = 0;
                        jogador.frame = 0;
                    }
                }
                if (rodando)
                {
                    if (sala4.estado == ESTADO4_JOGANDO)
                    {
                        al_get_keyboard_state(&teclado);
                        moverJogadorSala4(&jogador, sala4.lousaResolvida, &teclado);
                    }
                    else
                    {
                        jogador.frame = 0;
                    }
                    atualizarSala4(&sala4, &jogador);
                    if (sala4.estado == ESTADO4_CONCLUIDA)
                    {
                        // libera as imagens utilizadas na Sala 4
                        liberarImagens4(&imagens4);
                        sala4ImagensCarregadas = 0;
                        jogador.sala = 5;
                    }
                }
            }
            else if (jogador.sala == 5)
            {
                if (!sala5Iniciada)
                {
                    sala5Iniciada = 1;
                    if (!carregarImagens5(&imagens5))
                    {
                        liberarImagens5(&imagens5);
                        rodando = 0;
                    }
                    else
                    {
                        sala5ImagensCarregadas = 1;
                        iniciarSala5(&sala5, &jogador);
                    }
                }
                if (rodando)
                {
                    if (sala5.estado == ESTADO5_FABRICA || sala5.estado == ESTADO5_BOMBARDEIO ||
                        sala5.estado == ESTADO5_SUBSOLO)
                    {
                        al_get_keyboard_state(&teclado);
                        moverJogadorSala5(&jogador, &teclado);
                    }
                    else
                    {
                        jogador.frame = 0;
                    }
                    atualizarSala5(&sala5, &jogador);

                    if (sala5.estado == ESTADO5_CONCLUIDA)
                    {
                        fundoSala6 = al_load_bitmap(ARQ_FUNDO_SALA6);

                        if (fundoSala6 != NULL)
                        {
                            iniciarSala6(&jogador);
//ADD AQUI TMBM
                            liberarImagens5(&imagens5);
                        sala5ImagensCarregadas = 0;
                        //ATE AQUI
                        }
                        else
                        {
                            fprintf(stderr, "Erro ao carregar %s\n", ARQ_FUNDO_SALA6);
                            rodando = 0;
                        }
                    }
                }
            }

            else if (jogador.sala == 6)
            {
                if (portao6Liberado)
                {
                    if (quadroFadeFinal6 < FINAL6_FADE_QUADROS)
                    {
                        quadroFadeFinal6++;
                    }
                    else if (jogador.x < FINAL6_FIM_X)
                    {
                        jogador.x += FINAL6_PASSO;
                        jogador.contador++;

                        if (jogador.frame == 0)
                        {
                            jogador.frame = 1;
                        }
                        if (jogador.contador >= FINAL6_TROCA_FRAME)
                        {
                            jogador.contador = 0;
                            jogador.frame = (jogador.frame == 1) ? 2 : 1;
                        }

                        if (jogador.x >= FINAL6_FIM_X)
                        {
                            jogador.x = FINAL6_FIM_X;
                            jogador.frame = 0;
                            jogador.contador = 0;
                        }
                    }
                    else if (paginaFinal6 < 0)
                    {
                        quadroPausaFinal6++;
                        if (quadroPausaFinal6 >= FINAL6_PAUSA_QUADROS)
                        {
                            paginaFinal6 = 0;
                        }
                    }
                    else if (paginaFinal6 == FINAL6_TOTAL_CARDS &&
                             quadroEncerramentoFinal6 < FINAL6_FADE_QUADROS)
                    {
                        quadroEncerramentoFinal6++;
                    }
                }
                else if (!mural6Aberto && !bilhete6Aberto)
                {
                    al_get_keyboard_state(&teclado);
                    moverJogadorSala6(&jogador, &teclado);
                }
            }

            else
            {
                sala.tempo++;
                if (sala.estado == ESTADO_JOGANDO)
                {
                    al_get_keyboard_state(&teclado);
                    // faz o personagem andar de acordo com a tecla pressionada
                    moverJogador(&jogador, &teclado);
                }
                else
                {
                    jogador.frame = 0;
                }
                // transicao da porta: silencia a musica durante o fade
                if (sala.estado == ESTADO_PORTA)
                {
                    if (!portaTocada)
                    {
                        portaTocada = 1;
                        if (musica != NULL)
                        {
                            al_set_audio_stream_playing(musica, false);
                        }
                        if (somPorta != NULL)
                        {
                            al_play_sample(somPorta, 1.0, 0.0, 1.0,
                                           ALLEGRO_PLAYMODE_ONCE, NULL);
                        }
                    }
                    sala.tempoPorta++;
                    if (sala.tempoPorta >= PORTA_DURACAO)
                    {
                        jogador.sala = 2;
                        sala.estado = ESTADO_CONCLUIDA;
                        // o jogo nao volta para a Sala 1, entao o fundo dela pode ser liberado
                        al_destroy_bitmap(fundo);
                        fundo = NULL;
                    }
                }
            }
            redesenhar = 1;
        }

        if (rodando && redesenhar && al_is_event_queue_empty(fila))
        {
            redesenhar = 0;
            if (quadroAbertura < ABERTURA_TITULO + ABERTURA_FADE)
            {
                desenharTelaInicial(fonte_titulo, quadroAbertura);
            }
            else if (jogador.sala == 2)
            {
                desenharSala2(&sala2, &jogador, fundoSala2, spritesheet, mapaSala2, pinos, papeis,
                              fonte, fonte_titulo, fonte_descricao);
            }
            else if (jogador.sala == 3)
            {
                desenharSala3(&jogador, fundoGalpao, spritesheet, fonte, documentosSala3);
                if (muralSala3.aberto)
                {
                    desenharMuralSala3(&muralSala3, fonte);
                }
                if (muralSala3.leitura >= 0)
                {
                    ALLEGRO_BITMAP *imagem = documentosSala3[muralSala3.leitura].imagemChao;

                    al_clear_to_color(al_map_rgb(23, 18, 14));
                    al_draw_scaled_bitmap(imagem,
                                          0, 0, al_get_bitmap_width(imagem), al_get_bitmap_height(imagem),
                                          384, 12, 512, 640, 0);

                    al_draw_text(fonte, al_map_rgb(235, 209, 153),
                                 LARGURA_TELA / 2, 673, ALLEGRO_ALIGN_CENTER,
                                 "Espaco para fechar o documento");
                }
                if (muralSala3.cardAberto)
                {
                    desenharCardSala3(fonte, fonte_titulo);
                }
                desenharFlash(&jogador);
            }

            else if (jogador.sala == 4)
            {
                if (sala4ImagensCarregadas)
                {
                    desenharSala4(&sala4, &jogador, &imagens4, spritesheet,
                                  fonte, fonte_titulo, fonte_descricao);
                }
            }
            else if (jogador.sala == 5)
            {
                if (sala5ImagensCarregadas)
                {
                    desenharSala5(&sala5, &jogador, &imagens5, spritesheet,
                                  fonte, fonte_titulo, fonte_descricao);
                }
            }

            else if (jogador.sala == 6 && portao6Liberado)
            {
                desenharCenario(fundoFinal6);
                desenharJogador(&jogador, spritesheet);
                if (quadroFadeFinal6 < FINAL6_FADE_QUADROS)
                {
                    int opacidade = 255 * (FINAL6_FADE_QUADROS - quadroFadeFinal6)
                                    / FINAL6_FADE_QUADROS;

                    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                                             al_map_rgba(0, 0, 0, opacidade));
                }
                if (paginaFinal6 >= 0 && paginaFinal6 < FINAL6_TOTAL_CARDS)
                {
                    desenharSinteseFinal6(paginaFinal6, fonte, fonte_titulo);
                }
                else if (paginaFinal6 == FINAL6_TOTAL_CARDS)
                {
                    int opacidade = 255 * quadroEncerramentoFinal6
                                    / FINAL6_FADE_QUADROS;

                    al_draw_filled_rectangle(0, 0, LARGURA_TELA, ALTURA_TELA,
                                             al_map_rgba(0, 0, 0, opacidade));

                    if (quadroEncerramentoFinal6 == FINAL6_FADE_QUADROS)
                    {
                        al_draw_text(fonte_titulo, al_map_rgb(238, 224, 196),
                                     LARGURA_TELA / 2.0f,
                                     (ALTURA_TELA - al_get_font_line_height(fonte_titulo)) / 2.0f,
                                     ALLEGRO_ALIGN_CENTER, "FIM");
                    }
                }
            }
            else if (jogador.sala == 6)
            {
                desenharSala6(&jogador, fundoSala6, spritesheet,
                              fonte, fonte_titulo, fonte_descricao,
                              mural6Aberto, cartao6Selecionado,
                              escolhasMural6, totalEscolhasMural6,
                              estacoes6Concluidas, avisoMural6);
                if (bilhete6Aberto)
                {
                    desenharBilheteSala6(fonte, fonte_titulo);
                }
            }

            else
            {
                desenharCenario(fundo);
                desenharJogador(&jogador, spritesheet);
                desenharIcone(&jogador, &sala, fonte);
                desenharHUD(&jogador, fonte);
                desenharProgresso(&sala, fonte);
                desenharPainel(&sala, fonte);
                desenharProvaFinal(&sala, fonte);
                desenharIdentidade(fonte_titulo, fonte_descricao);
                desenharFlash(&jogador);
                desenharCard(&sala, fonte, fonte_titulo);
                desenharTransicao(&sala, fonte);
            }
            al_flip_display();
        }
    }

    if (somPorta != NULL)
        al_destroy_sample(somPorta);
    if (musica != NULL)
        al_destroy_audio_stream(musica);
    al_destroy_font(fonte);
    al_destroy_font(fonte_descricao);
    al_destroy_font(fonte_titulo);
    al_destroy_bitmap(papeis);
    al_destroy_bitmap(pinos);
    al_destroy_bitmap(mapaSala2);
    al_destroy_bitmap(fundoSala2);
    liberarImagens4(&imagens4);
    liberarImagens5(&imagens5);
    if (fundoGalpao != NULL)
    {
        al_destroy_bitmap(fundoGalpao);
    }
    al_destroy_bitmap(spritesheet);
    al_destroy_bitmap(fundo);
    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    for (int i = 0; i < TOTAL_DOCUMENTOS_SALA3; i++)
    {
        if (documentosSala3[i].imagemChao != NULL)
        {
            al_destroy_bitmap(documentosSala3[i].imagemChao);
        }

        if (muralSala3.miniaturas[i] != NULL)
        {
            al_destroy_bitmap(muralSala3.miniaturas[i]);
        }
    }

    if (fundoSala6 != NULL)
    {
        al_destroy_bitmap(fundoSala6);
    }

    if (fundoFinal6 != NULL)
    {
        al_destroy_bitmap(fundoFinal6);
    }

    al_destroy_display(tela);
    return 0;
}
