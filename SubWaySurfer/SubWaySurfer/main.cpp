#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 360
#define IMM2D_HEIGHT 600
#define IMM2D_SCALE 2
#define IMM2D_WINDOW_TITLE "Subway Dall'Alto"
#include "immediate2d.h"

const int PY = 470;                     // il giocatore sta sempre qui, si muove il resto

int corsia;
float gx, vel, strada;


void nuovaPartita();
void comandi(char t);
void aggiorna();
void disegnaTutto();
void disegnaSfondo();
void disegnaGiocatore();
int centro(int c) { return 80 + c * 100; }

// ---------- RUN ----------
void run() {
	UseDoubleBuffering(true);
	nuovaPartita();

	while (true) {
		char t = LastKey();
		if (t == Esc) CloseWindow();
		comandi(t);
		aggiorna();
		disegnaTutto();
		Present();
		Wait(12);
	}
}


void nuovaPartita() {
	corsia = 1; gx = 180; vel = 3.2f; strada = 0;
}

void comandi(char t) {
	if (t == 'r') nuovaPartita();

	int nuova = corsia;
	if ((t == 'a' || t == Left) && corsia > 0) nuova--;
	if ((t == 'd' || t == Right) && corsia < 2) nuova++;
	corsia = nuova;
}

void aggiorna() {
	if (vel < 8) vel += 0.0007f;
	strada += vel;
	gx += (centro(corsia) - gx) * 0.3f;
}

// ---------- DISEGNO ----------
void disegnaSfondo() {
	DrawRectangle(0, 0, 360, 600, MakeColor(38, 34, 34));
	int s = int(strada);
	for (int c = 0; c < 3; c++) {
		int x = centro(c);
		for (int y = s % 28 - 28; y < 600; y += 28)          // le travi di legno
			DrawRectangle(x - 36, y, 72, 9, MakeColor(68, 52, 40));
		DrawRectangle(x - 26, 0, 5, 600, MakeColor(120, 125, 135));
		DrawRectangle(x + 21, 0, 5, 600, MakeColor(120, 125, 135));
	}
	DrawRectangle(0, 0, 28, 600, MakeColor(24, 26, 36));
	DrawRectangle(332, 0, 28, 600, MakeColor(24, 26, 36));
}

void disegnaGiocatore() {
	int x = int(gx), r = 14;
	int o = 4;
	DrawCircle(x + o, PY + o, 14, MakeColor(0, 0, 0, 120));
	int passo = int(strada / 12) % 2 ? 6 : -6;
	DrawCircle(x - 7, PY + passo + r / 2, r / 3, Black);
	DrawCircle(x + 7, PY - passo + r / 2, r / 3, Black);
	DrawCircle(x, PY, r, MakeColor(40, 220, 110), Black);
	DrawCircle(x, PY - 3, r / 2, MakeColor(255, 200, 160), Black);
}

void disegnaTutto() {
	disegnaSfondo();
	disegnaGiocatore();
}

