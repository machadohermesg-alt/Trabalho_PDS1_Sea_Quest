/**
 * @file Trabalho seaquest_v0_documentado.c
 * @brief Trabalho de PDS1 UFMG com inspiracao no jogo SeaQuest 1983 do atari
 * 
 * Objetivo e simples coletar as bolinhas verdes e trazer para superficie sem que o misseis
 * vermelhos atinjam seu submarino e que nao fique sem oxigenio
 * 
 * Um agradicmento ao professores Pedro Olmo e Clodoveu Augusto, professores da disciplina
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <math.h>
#include <string.h>
#include  <time.h>
#include <stdlib.h>







/**
 * @brief Dados do submarino controlado pelo jogador.
 *
 * As coordenadas (x, y) correspondem ao canto superior esquerdo do
 * submarino. dir_x e dir_y representam a direcao solicitada pelo teclado
 * (-1, 0 ou 1, normalmente). A velocidade e medida em pixels por quadro.
 * O campo oxygen
 * submarino possui nitro presionando a tecla LSHIFT e C que recupera a barra de oxigenio a custo de 3 pontos
 * 
 */
typedef struct Sub {
	float x, y;
	int vel;	
	int dir_x;
	int dir_y;
	float oxygen;
	int turbo;
	int c;
	
	ALLEGRO_COLOR color;
} Sub;

/**
 * @brief Dados de um objeto movel no oceano.
 *
 * O nome da estrutura e os campos dir_x e foe foram mantidos para
 * futuras etapas. No codigo atual, existem dois objetivos amigo(circulo verde) e o missel (figura vermelha)
 *  
 */
typedef struct Diver {
	float x,y;
	int dir_x;
	float vel;
	int foe; // Indicador reservado para diferenciar mergulhadores e inimigos.
	int y_senoidal; //ira ser um modificador para uma moviventacao senoidal
	float y_base; //precisamos de um base para conseguir fazer as ocilacoes como acontece com y = 0 no sin(x) do grafico
	ALLEGRO_COLOR color;
} Diver;






/* Frequencia de atualizacao do jogo, em quadros por segundo.
 * As velocidades das estruturas sao medidas em pixels por quadro. */
const float FPS = 100;

/* Dimensoes da janela, tamanho do submarino e velocidades previstas.
 subarino e do mar
 */
const int SCREEN_W = 960;
const int SCREEN_H = 540;
const int SUB_HEIGHT = 20;
const int SUB_WIDTH = 80;
const int SUB_VEL_ABOVE = 5;
const int SUB_VEL_SEA = 1;

/* Constantes reservadas para a implementacao dos objetos e do oxigenio.
  */
#define NUM_DIVERS 12
const int DIVER_WIDTH = 8;
const int DIVER_HEIGHT = 3;
const int MAX_OXYGEN = 12;

/* Dimensoes previstas para inimigos e amigos */

const int FOE_WIDTH = 32;
const int FOE_HEIGTH = 14;

/* Altura da faixa superior da tela e pontuacao corrente.
 */
int SEA_LEVEL;
int SCORE = 0;

/* Recursos globais: cores e fonte para a interface.
 * SKY_COLOR e as distancias maximas de colisao estao reservadas
 */
ALLEGRO_COLOR SEA_COLOR;
ALLEGRO_COLOR SKY_COLOR;
ALLEGRO_FONT *size_32;
ALLEGRO_FONT *size_16;





/**
 * @brief Inicializa o nivel da superficie, as cores e a fonte global.
 *
 * Define SEA_LEVEL como um sexto da altura da tela, define as cores
 * SEA_COLOR e SKY_COLOR e carrega a fonte "arial.ttf" no tamanho 32.
 * 
 */
void initGlobalVars() {
	SEA_LEVEL = SCREEN_H/6;
	SEA_COLOR = al_map_rgb(15, 19, 227);
	SKY_COLOR = al_map_rgb(7, 231, 232);
	size_32 = al_load_font("arial.ttf", 32, 1);
	size_16 = al_load_font("arial.ttf", 16, 1);
  
}


/**
 * @brief Desenha o fundo azul escuro, a faixa superior azul claoro e a pontuacao.
 * 
 * @note Desenha a barra de oxigenio e o tempo
 * @note O vetor text_score comporta somente tres caracteres numericos
 *       e o terminador '\0'; o codigo original usa sprintf sem limite.
 * 
 * SEPAREI UNS INTENS COMO DRAW OXIGENIO E DRAW TEMPO PARA MELHOR VIZUALIZACAO
 */
void drawScenario(Sub sub, int time) {

   al_clear_to_color(SEA_COLOR);   
   
   al_draw_filled_rectangle(0, 0, SCREEN_W, SEA_LEVEL, SKY_COLOR); 



	
   
  /** 
   *  @brief Tutorial inicial
   
   */
   char text_score[4];
   sprintf(text_score, "%d", SCORE);
	//3.5 segundos tutorial
    if(time < 350){
		al_draw_text(size_16, al_map_rgb(0, 0, 0), SCREEN_W/2, 1.4*SCREEN_H/4, ALLEGRO_ALIGN_CENTER,  "Seu objetivo e pegar os objetos verdes levando-os para superficie e fugir dos vermelhos");
		al_draw_text(size_16, al_map_rgb(0, 0, 0), SCREEN_W/2, 1.8*SCREEN_H/4, ALLEGRO_ALIGN_CENTER,  "Aperte C para recuperar todo oxigenio, a custo de 3 pontos");
		al_draw_text(size_16, al_map_rgb(0, 0, 0), SCREEN_W/2, 2.2*SCREEN_H/4, ALLEGRO_ALIGN_CENTER, "Aperte LSHIFT para turbo");
		al_draw_text(size_16, al_map_rgb(0, 0, 0), SCREEN_W/2, 2.6*SCREEN_H/4, ALLEGRO_ALIGN_CENTER, "Voce pode carregar no maximo 5 objetos verdes"); 
		al_draw_text(size_16, al_map_rgb(0, 0, 0), SCREEN_W/2, 3*SCREEN_H/4, ALLEGRO_ALIGN_CENTER, "E CUIDADO COM SEU OXIGENIO"); 

	}
   al_draw_text(size_32, al_map_rgb(0, 200,0 ), 10, 10, 0, text_score);
   


}
/**
 * @brief Desenha o tempo na cor verde
 * @note O tempo esta apenas para 59:59 (escolha design pra fica centralizado e tambem ninguem jogaria por tanto tempo)
 * @note claro se fosse um jogo comercial seria tratado com mais carinho essa escolha de deisgn
 * @note a centralizacao foi pensando em centralizar a tela/2 - quantos caracteres existem *tamanho medio da letra (um chute)
 */
void drawTempo(int time, int cima){
	time = time/100;
	char texto_tempo[15];
	if(time <60){
		if(time <10){
			sprintf(texto_tempo, "Tempo: 00:0%d", (int) time);
		}else{
			sprintf(texto_tempo, "Tempo: 00:%d", (int) time);
		}
		
	}else{
		
		int minutos = time/60;
		int segundos = time%60;
		if(minutos<10){
			
			if(segundos<10){
				sprintf(texto_tempo, "Tempo: 0%d:0%d", minutos, segundos);
			}else{
				sprintf(texto_tempo, "Tempo: 0%d:%d", minutos, segundos);
			}
		
		}else{
			if(segundos<10){
				sprintf(texto_tempo, "Tempo: %d:0%d", minutos, segundos);
			}else{
				sprintf(texto_tempo, "Tempo: %d:%d", minutos, segundos);
			}
		}	
			}
	if(cima==1){
		al_draw_text(size_32, al_map_rgb(0,200,0), SCREEN_W/2 , 10, ALLEGRO_ALIGN_CENTER, texto_tempo);
	}else{
		al_draw_text(size_32, al_map_rgb(0,200,0), SCREEN_W/2 , SCREEN_H/2-50, ALLEGRO_ALIGN_CENTER, texto_tempo);
	}
   	



}
void drawOxigenio(Sub sub){
	float oxigenio = sub.oxygen;
	

		//testando  a barra de oxigenio, (inicialx,0),(inicialx,inicialy), (fimx,iniciay), (fimx,fimy) C cor
	// ou 200-10 = 190 de largura e 30-10=20 de altura
	// Como definir que comeca com -10, ent criando uma funcao linear, tal que f(MaxOxigenio) = -10
	//e f(0) = -200, temos 12a-200=-10=> a=190/12=> f(x)= 190/12*x -200, onde x = oxigenio que varia
	al_draw_filled_rectangle(SCREEN_W-200, 10, SCREEN_W+(190.0/12)*oxigenio-200,30,al_map_rgb(64, 220, 19));
}

/**
 * @brief Inicializa posicao, velocidade, direcoes, oxigenio e cor.
 * @param sub Ponteiro para o submarino a ser inicializado.
 *
 * O submarino comeca no limite da faixa superior
 * 
 */
void initSub(Sub *sub) {
	sub->x = 0;
	sub->y = SEA_LEVEL - SUB_HEIGHT/2;
	sub->vel = SUB_VEL_ABOVE;
	sub->dir_x = 0;
	sub->dir_y = 0;
	sub->oxygen = MAX_OXYGEN;
	sub->turbo =0;
	sub->color = al_map_rgb(230, 230, 0);
	sub->c=0;
}


/**
 * @brief Imprime os atributos de um objeto para depuracao.
 * @param d Objeto cujos dados serao exibidos.
 * @param id Identificador exibido na mensagem.
 * @note Funcao auxiliar disponivel, mas nao chamada no laco principal.
 */
void printDiver(Diver d, int id) {
	printf("\n(%d) %.1f %.1f %d %d %d", id, d.x, d.y, d.dir_x, d.vel, d.foe);
}



/**
 * @brief Inicializa um unico objeto circular verde.
 * @param diver Ponteiro para o objeto a ser inicializado.
 *
 * Define a posicao inicial em (0, SCREEN_H/2), velocidade 1,
 * dir_x igual a 1 e foe igual a 0. Nao cria um vetor, nao sorteia
 * caracteristicas e nao distribui objetos por diferentes profundidades.
 */
int gera0_1(){
	return rand()%2;
}
int veloAleatoria_1_3(){
	return 1+ rand()%3;
}


int  direita_esquerda(){
	int x = gera0_1();
	if(x==1){
		return  1;
	}
		return -1;
}
//margem segura para respirar no aleatorioY normal
float aleatorioY(){
	return  SEA_LEVEL+SUB_HEIGHT+FOE_HEIGTH + rand()%(SCREEN_H-SEA_LEVEL-SUB_HEIGHT-2*FOE_HEIGTH+1);
}
//como tera uma aplitude de 30 que irei definir da funcao seno colocar aqui
float aleatorioY_Senoidal(){
	return  SEA_LEVEL+SUB_HEIGHT+FOE_HEIGTH+30 + rand()%(SCREEN_H-SEA_LEVEL-SUB_HEIGHT-2*FOE_HEIGTH-60+1);
}
void initInimigo(Diver *diver) {
	//10 e garantia pra fica fluido
	 diver->dir_x =direita_esquerda();
	 if(diver->dir_x==1){
	 	diver->x=-10;
	 }else{
	 	diver->x =SCREEN_W+10;
	 }
	 diver->y_senoidal = gera0_1();
	 if(diver->y_senoidal==1){
		diver->y= aleatorioY_Senoidal();
		diver->y_base = diver->y;
	 }else{
		diver->y = aleatorioY();
	 }
	
	diver->vel = veloAleatoria_1_3();
	diver->foe=0;
	
	diver->color = al_map_rgb(255,0,0);

	
	
}
void initAmigo(Diver* diver){
//10 garantia que fiue fluido
 diver->dir_x =direita_esquerda();
	 if(diver->dir_x==1){
	 	diver->x=-10;
	 }else{
	 	diver->x =SCREEN_W+10;
	 }
	 diver->y_senoidal = gera0_1();
	 if(diver->y_senoidal==1){
		diver->y= aleatorioY_Senoidal();
		diver->y_base = diver->y;
	 }else{
		diver->y = aleatorioY();
	 }
	
	diver->vel = veloAleatoria_1_3();
	diver->foe = gera0_1();
	diver->foe=1;
	
	diver->color = al_map_rgb(0, 200, 0);
	

	
}


/**
 * @brief Desenha o submarino como um retangulo preenchido arredondado.
 * @param sub Estado utilizado para obter a posicao e a cor do desenho.
 *
 * As dimensoes sao definidas pelas constantes SUB_WIDTH e SUB_HEIGHT.
 */
void drawSub(Sub sub) {
	if(sub.turbo==0 || sub.oxygen <=MAX_OXYGEN/4){
			al_draw_filled_rounded_rectangle(sub.x, sub.y, sub.x+SUB_WIDTH, sub.y+SUB_HEIGHT, SUB_WIDTH/3, SUB_HEIGHT/3, sub.color);
	}else if (sub.turbo==1){
		al_draw_filled_rounded_rectangle(sub.x, sub.y, sub.x+SUB_WIDTH, sub.y+SUB_HEIGHT, SUB_WIDTH/3, SUB_HEIGHT/3,al_map_rgb(255, 140, 0));
	}
	

}






/**
 * @brief Atualiza a posicao do submarino de acordo com o teclado.
 * @param s Ponteiro para o submarino a ser atualizado.
 *
 * A cada quadro, soma dir_x * vel a x e dir_y * vel a y Possui sistema de velocidade menor
 * em quanto mais profundo esta o submarino. E boost e o c
 */

void updateSub(Sub *s, int *playling, int time, int *SCORE) {

if(s->c==1 && *SCORE >= 3){

	s->oxygen = MAX_OXYGEN;
	*SCORE = *SCORE-3;
	s->c =0;
}





//
float boost =1;
float gasto_oxigenio_boost = 1;
if(s->turbo==1 && s->oxygen >MAX_OXYGEN/4){
	boost =1.7;
	gasto_oxigenio_boost =2.2;
}


//fica mais lento e limita 
//Comeca com a velocidade "normal" dps ir diminuindo gradualmente com altura, comecando com velocidade padrao pois y inicial do sub e SEA_LEVEL -SUBHEIGHT/2
		//logo se cancelam e velocidade = 1
    float controle_velocidade =  s->y/(SEA_LEVEL-SUB_HEIGHT/2);
	//Posicao momentanea
	s->x += s->dir_x * boost*s->vel/controle_velocidade;
	s->y += s->dir_y * boost*s->vel/controle_velocidade;
	
	
	// conferindo verticalmente
	//Caso Esteja querendo subir, ou seja o y<SEA_LEVEL-SUB/2, colocamos o sub no limite da tela
	if(s->y < SEA_LEVEL-SUB_HEIGHT/2){
		s->y  =SEA_LEVEL-SUB_HEIGHT/2;
		

	//Igualmente caso esteja crescendo muito ultrapssando a tela volte para o limte da tela inferior	
	}else if(s->y > SCREEN_H-SUB_HEIGHT){
		s->y = SCREEN_H-SUB_HEIGHT;
	}

	//horizontalmente

	//caso sub esteja indo para esquerda da tela volte para x inicial
	if(s->x <0){
		s->x=0;
	//Analogamente como o pixo (0,0) do e no meio na ponta esquerda e necessario retirar o tamanho dele	
	}else if(s->x >SCREEN_W-SUB_WIDTH){
		s->x = SCREEN_W-SUB_WIDTH;
	}
	//oxigenio pode ser colocado um sistema de dificulade(se for implementaod no menu)
	//nosso max oxigenio e 12 logo, em 12s o oxigenio acaba por default
	//printf("oxigenio %.7f\n",s->oxygen);
	if(s->y<=SEA_LEVEL+10-SUB_HEIGHT/2 &&s->oxygen< MAX_OXYGEN){
		//5 vezes mais rapido que a perca para deixa o jogo mais dinamico
		s->oxygen = s->oxygen+(5/FPS);
	}else if(s->y<=SEA_LEVEL+10-SUB_HEIGHT/2 &&s->oxygen== MAX_OXYGEN){
		s->oxygen= MAX_OXYGEN;
	}else{
		//perde 1 de oxigenio por segundo
		s->oxygen = s->oxygen-((1/FPS)*gasto_oxigenio_boost);
	}
	if(s->oxygen <=0){
		*playling=0;
	
	}

	}
	//movimento senoidal com ampitude de 30 pra cima e para baixo.
	void movimento_Senoidal(Diver *diver, int time){
		double fase = time * 0.05;
		diver->y = diver->y_base  + 30*sin(fase);
	}




/**
 * @brief Desenha o objeto como um circulo preenchido.
 * @param diver Objeto que fornece centro e cor do circulo.
 *
 * O raio do circulo e fixo em 10 pixels; DIVER_WIDTH e
 * DIVER_HEIGHT ainda nao sao utilizados no desenho.
 */
void drawAmigo(Diver diver) {

	al_draw_filled_circle(diver.x, diver.y, 10, diver.color);
	

}
void drawInimigo(Diver diver){
	//comprimento sera a metade e altura tb, pouco arredondado
	al_draw_filled_rounded_rectangle(diver.x, diver.y, diver.x+SUB_WIDTH/2, diver.y+SUB_HEIGHT/2, SUB_WIDTH/9, SUB_HEIGHT/9, diver.color);
}


/**
 * @brief sera implementada a capcidade de carregamento das pessoas visualmente
 * 
 * 
 * 
 */
void drawCapacidadeArmazenamentoPessoas(int scoreAux){
	
	if(scoreAux == 0){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(255,255,255));
	}
	if(scoreAux==1){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(255,255,255));
	}
	if(scoreAux==2){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(255,255,255));
	}
	if(scoreAux==3){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(255,255,255));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(255,255,255));
	}
	if(scoreAux==4){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(255,255,255));
		
	}if(scoreAux==5){
		al_draw_filled_circle(SCREEN_W-180,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-140,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-100,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-60,60, 10, al_map_rgb(0,200,0));
		al_draw_filled_circle(SCREEN_W-20,60, 10, al_map_rgb(0,200,0));
		char texto_max[50];
		sprintf(texto_max,"Capacidade maxima atingida");
		///tamanho 16
		al_draw_text(size_16, al_map_rgb(255, 0, 0), SCREEN_W-208, 75, 0, texto_max);

	}


}


/**
 * @brief Desloca um unico objeto horizontalmente para a direita.
 * @param diver Ponteiro para o objeto cuja posicao sera atualizada.
 *
 * Acrescenta vel a coordenada x em cada quadro. 
 */
void updateDiver(Diver *diver, int time, int SCORE) {
	int Dificuldade;
	float mult_velocidade;


	
	/*
	 Dificuldade se baseia simplesmente em trazer o mergulhador para mais perto
	 ou seja quanto menor a dificuldade mais dificil e junto com mult de velocidade
	 tudo se baseando no no tempo e score
	*/
	if(time<=3000 && SCORE <=30){
		//30s e o score menor igual a 30
		 Dificuldade =200;//quanto menor o numero nos positivos mais dificl sera
		 mult_velocidade =1;
	}else if (time<=6000 && SCORE<=50){
		Dificuldade =100;
		mult_velocidade =1.3;
	}else{
		Dificuldade=50;
		mult_velocidade =1.6;
	}
	

	if(diver->y_senoidal==1){
		movimento_Senoidal(diver,time);
	}
	
	diver->x += diver->dir_x*diver->vel;

			//trocar direcao e voltar
	if(diver->x<0-Dificuldade){
		diver->dir_x=1;
		if(diver->y_senoidal==1){
			diver->y_base = aleatorioY_Senoidal();
			movimento_Senoidal(diver,time);
		}else{
			diver->y= aleatorioY();
		}
		
		diver->vel=veloAleatoria_1_3()*mult_velocidade;

	}else if(diver->x  >SCREEN_W -FOE_WIDTH+Dificuldade){
		diver->dir_x=-1;
		if(diver->y_senoidal==1){
			diver->y_base = aleatorioY_Senoidal();
			movimento_Senoidal(diver,time);
		}else{
			diver->y= aleatorioY();
		}
		diver->vel=veloAleatoria_1_3()*mult_velocidade;
	}
	
	

//iniciando o amigo apos coleta-lo

}
void initDiverAposPonto(Diver *diver, int time) {
	 diver->dir_x =direita_esquerda();
	 if(diver->dir_x==1){
		//margem
	 	diver->x=-100;
	 }else{
		//para da um margem
	 	diver->x =SCREEN_W-FOE_WIDTH+100;
	 }
	diver->y_senoidal = gera0_1();
	if(diver->y_senoidal==1){
		diver->y = aleatorioY_Senoidal();
		diver->y_base = diver->y;
		movimento_Senoidal(diver,time);
	}else{
		diver->y = aleatorioY();
	}
	
	diver->vel = veloAleatoria_1_3();
	


	//hitbox implemetada desenhando um caixa para o amigo e o missel(inimigo)
}
void colisao(Diver *diver, Sub sub, int *scoreAux, int *playing, int time){

	int largura,altura;
	float x1,y1;
	if(diver->foe==1){
		//canto superior esquerdo da caixa que  circulo de raio 10 esta inscrito
		x1 = diver->x-10;
		y1= diver->y-10;
		largura = 20;
		 altura =20;
		//raio e 10
	}else if(diver->foe==0){
		x1= diver->x;
		y1=diver->y;
		 largura = SUB_WIDTH/2;
		 altura = SUB_HEIGHT/2;
	}	 
	

	
	//colidiu
	/*
	COLISAO X
	1) verifica se diver na sua posicao a esquerda e menor igual que submarino+sua largura(esta dentro)
	2)dps analisa se sua largura ou seja, na direita dele e maior que sub na sua posicao inicial a esquerda
	
	COLISAO Y como no allegro o y cresce para baixo fica invertido
	1) o primeiro olha se posicao base da altura do diver e maior que altura do submarino
	2)se attura diver e menor que altura submarino 

	juntando tudo temos uma colisao
	
	*/
	if(x1<=sub.x+SUB_WIDTH && x1+largura>=sub.x &&y1<=sub.y+SUB_HEIGHT &&y1+altura>=sub.y){
		//Regastou
		if(diver->foe==1 && *scoreAux<5){
			//implementando a mecanica de levar ate superficie para contar 
			*scoreAux=*scoreAux+1;
			drawCapacidadeArmazenamentoPessoas(*scoreAux);
			//Joga o diver em outra posicao
			initDiverAposPonto(diver,time);
		//Colidiu com inimigo	
		
		}else if(diver->foe==0){
			*playing=0;
		}
	}


}
	

 
/**
 * @brief Inicializa a Allegro e executa o laco principal do jogo.
 *
 * Inicializa os modulos graficos, o temporizador, a janela, o teclado
 * e a fila de eventos. Cria um Sub e um Diver. A cada evento do timer,
 * desenha o cenario, atualiza as duas posicoes e apresenta o quadro.
 * As teclas W, A, S e D controlam a direcao; fechar a janela encerra
 * o laco. Ao terminar, apresenta uma tela com a pontuacao corrente.
 *
 *
 * @return 0 em caso de encerramento normal, ou -1 em determinadas
 *         falhas de inicializacao.
 */
int main(int argc, char **argv){

	srand(time(NULL));
	
	ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
	ALLEGRO_TIMER *timer = NULL;
   
	// ----------------------- Rotinas de inicializacao -----------------------
    
	// Inicializa a biblioteca Allegro.
	if(!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}
	
    // Inicializa o modulo de primitivas graficas da Allegro.
    if(!al_init_primitives_addon()){
		fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }	
	
	// Inicializa o modulo de carregamento de imagens (ainda nao utilizado).
	if(!al_init_image_addon()){
		fprintf(stderr, "failed to initialize image module!\n");
		return -1;
	}
   
	// Cria um temporizador que gera eventos a cada 1.0/FPS segundos.
    timer = al_create_timer(1.0 / FPS);
    if(!timer) {
		fprintf(stderr, "failed to create timer!\n");
		return -1;
	}
 
	// Cria uma janela de SCREEN_W por SCREEN_H pixels.
	display = al_create_display(SCREEN_W, SCREEN_H);
	if(!display) {
		fprintf(stderr, "failed to create display!\n");
		al_destroy_timer(timer);
		return -1;
	}

	// Habilita a entrada por teclado.
	if(!al_install_keyboard()) {
		fprintf(stderr, "failed to install keyboard!\n");
		return -1;
	}
	

	// Inicializa o modulo de fontes da Allegro.
	al_init_font_addon();

	// Inicializa o modulo que permite carregar fontes TrueType (TTF).
	if(!al_init_ttf_addon()) {
		fprintf(stderr, "failed to load tff font module!\n");
		return -1;
	}
	
	// Carrega novamente uma fonte local de tamanho 32 para uso na tela final.
    ALLEGRO_FONT *size_32 = al_load_font("arial.ttf", 32, 1);   
	if(size_32 == NULL) {
		fprintf(stderr, "font file does not exist or cannot be accessed!\n");
	}

 	// Cria a fila de eventos utilizada pelo laco principal.
	event_queue = al_create_event_queue();
	if(!event_queue) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(display);
		return -1;
	}
   


	// Registra eventos da janela (por exemplo, o clique no botao de fechar).
	al_register_event_source(event_queue, al_get_display_event_source(display));
	// Registra os eventos produzidos pelo temporizador.
	al_register_event_source(event_queue, al_get_timer_event_source(timer));
	// Registra eventos de pressionamento e liberacao de teclas.
	al_register_event_source(event_queue, al_get_keyboard_event_source());

	initGlobalVars();
	
	Sub sub;
	initSub(&sub);
	
	Diver ListaDiver[12];
	int contamigo =0;
	int continimigo =0;
	//Criando mergulhadores
	for(int i =0; i<12;i++){
		/*
		Possivel modelo de dificuldade entre facil, medio, dificil que sera determinado pelo
		o numero de amigos
		*/
		int dificuldade = 3; //default padrao (4 amigos)
		int valor = gera0_1();
		//garantimos pelo menos 1 inimigo e 1 amigo no inicio
		if(i==0){
			initAmigo(&ListaDiver[i]);
			contamigo++;
		}
		else if(i==1){
			initInimigo(&ListaDiver[i]);
			continimigo++;
		}

		//gera aleatorio, mas deixando como default 4 amigos
		else if(valor ==1 &&contamigo<=dificuldade){
			initAmigo(&ListaDiver[i]);
			contamigo++;
			//padrao 8 inimigos
		}else if(continimigo<12-(dificuldade+1)){
			initInimigo(&ListaDiver[i]);
			continimigo++;
		}else{
			initAmigo(&ListaDiver[i]);
			contamigo++;
		}
		
	}



	// Inicia a emissao de eventos periodicos pelo temporizador.
	al_start_timer(timer);
	int  time =1;
	int playing = 1;
	//Sera utilizado para implementar a mecanica de lavar ate superficie
	int scoreAux =0;
	while(playing) {
		
		ALLEGRO_EVENT ev;
		// Aguarda o proximo evento e armazena seus dados em ev.
		al_wait_for_event(event_queue, &ev);

		// A cada evento do temporizador, atualiza e desenha um quadro.
		if(ev.type == ALLEGRO_EVENT_TIMER) {

			drawScenario(sub, time);
			drawOxigenio(sub);
			if(time > 350){

			
			updateSub(&sub, &playing,time,&SCORE);
			for(int i = 0; i<12;i++){
				if(i<3){
					updateDiver(&ListaDiver[i], time, SCORE);
						if(ListaDiver[i].foe==1){
						drawAmigo(ListaDiver[i]);
					}else{
						drawInimigo(ListaDiver[i]);
					}
					
					colisao(&ListaDiver[i], sub, &scoreAux, &playing,time);
					
				}
				if(i>=3 && i<8 && time>=1000){
					updateDiver(&ListaDiver[i], time, SCORE);
						if(ListaDiver[i].foe==1){
						drawAmigo(ListaDiver[i]);
					}else{
						drawInimigo(ListaDiver[i]);
					}
					colisao(&ListaDiver[i], sub, &scoreAux, &playing,time);
				}
				if(i>=8 && time>=3000){
					updateDiver(&ListaDiver[i], time, SCORE);
						if(ListaDiver[i].foe==1){
						drawAmigo(ListaDiver[i]);
					}else{
						drawInimigo(ListaDiver[i]);
					}
					colisao(&ListaDiver[i], sub, &scoreAux, &playing,time);
				
				}
				
			}
		}
		
			//Mecanica de levar ate superficie para carregar os pontos!
			if(sub.y <= SEA_LEVEL-SUB_HEIGHT/2){
				SCORE = SCORE + scoreAux;
				scoreAux =0;
			}
		
			//como temos 100 frames por segundo entao 1000/100=10s
			//3000/100= 30s
		
			time++;
			int aux_tempo =1;
			drawTempo(time,aux_tempo);
			drawCapacidadeArmazenamentoPessoas(scoreAux);
			
			//if(time%100==0){
			//	printf("Segundos : %d\n", time/100);
			//}
			
			//printf("%d\n", SCORE);
			drawSub(sub);
			

			// Apresenta na janela o quadro que acabou de ser desenhado.
			al_flip_display();
		
		// Fecha a partida caso a janela seja encerrada.
		}else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			playing = 0;
		}

		// Ao pressionar uma tecla, altera a direcao de movimento.
		else if(ev.type == ALLEGRO_EVENT_KEY_DOWN) {

			switch(ev.keyboard.keycode) {
			// Tecla W: movimento para cima (no evento de pressionamento).
				case ALLEGRO_KEY_W:
					sub.dir_y--;
				break;

				case ALLEGRO_KEY_S:
					sub.dir_y++;
				break;

				case ALLEGRO_KEY_A:
					sub.dir_x--;
				break;

				case ALLEGRO_KEY_D:
					sub.dir_x++;
				break;

				case ALLEGRO_KEY_LSHIFT:
						sub.turbo=1;
				break;	
				
				case ALLEGRO_KEY_C:
					sub.c =1;
				break;	
				
			}
		}			

		else if(ev.type == ALLEGRO_EVENT_KEY_UP) {
			// Linha auxiliar de depuracao (desabilitada).
			//printf("\ncodigo tecla: %d", ev.keyboard.keycode);

			switch(ev.keyboard.keycode) {
			// Tecla W: interrompe a contribuicao da tecla para o movimento.
				case ALLEGRO_KEY_W:
					sub.dir_y++;
				break;

				case ALLEGRO_KEY_S:
					sub.dir_y--;
				break;

				case ALLEGRO_KEY_A:
					sub.dir_x++;
				break;

				case ALLEGRO_KEY_D:
					sub.dir_x--;
				break;	
				
				case ALLEGRO_KEY_LSHIFT:
					sub.turbo =0;
				break;	

				case ALLEGRO_KEY_C:
					sub.c =0;
				break;	
				

			}
		}			

	} // Fim do laco principal.
     
	// Aguarda brevemente, exibe a pontuacao e libera recursos.
	
	al_rest(2);
	
	
	char my_text[20];	
	int record; // Variavel reservada para o futuro sistema de recorde.
	// Limpa a tela com uma cor clara para o resultado final.

	//implementacao recorde
	FILE *arq = fopen("Recorde_Hermes.txt","r");
	if(arq==NULL){
		printf("Nao foi possivel encontrar o arquivo txt Recorde_Hermes.txt crie-o com 0");
		return 0;
	}
	fscanf(arq,"%d",&record);
	fclose(arq);
	if(SCORE>record){
		FILE *Sobrescreve = fopen("Recorde_Hermes.txt", "w");
		fprintf(Sobrescreve,"%d",SCORE);
		fclose(Sobrescreve);
		
	}
	
	char texto_HighScore[50];
	al_clear_to_color(al_map_rgb(230,240,250));
	if(SCORE> record){
		record= SCORE;
		sprintf(texto_HighScore, "NEW RECORD! HighScore: %d",record);
		sprintf(my_text, "Score: %d", SCORE);
	}else{
		sprintf(texto_HighScore, "HighScore: %d",record);
		sprintf(my_text, "Score: %d", SCORE);
	}
	int cima = 0;
	drawTempo(time,cima);
	al_draw_text(size_32, al_map_rgb(200, 0, 30), SCREEN_W/2, SCREEN_H/2, ALLEGRO_ALIGN_CENTER, my_text);
	al_draw_text(size_32,al_map_rgb(119, 0, 237),SCREEN_W/2, SCREEN_H/2+50,ALLEGRO_ALIGN_CENTER,texto_HighScore);
	


	
	
	
	// Apresenta a tela final na janela.
	al_flip_display();	
    al_rest(3);	
	
 
	al_destroy_timer(timer);
	al_destroy_display(display);
	al_destroy_event_queue(event_queue);
   
 
	return 0;
}