#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <stdlib.h>

#define SIZE 900

#define TITLE "Chess"

#define MARGIN 50

#define CELL_SIZE 100

#define BOARD_PATH "./images/boards/teal.png"

#define WHITE_KING "./images/pieces/white/king.png"
#define WHITE_QUEEN "./images/pieces/white/queen.png"
#define WHITE_ROOK "./images/pieces/white/rook.png"
#define WHITE_KNIGHT "./images/pieces/white/knight.png"
#define WHITE_BISHOP "./images/pieces/white/bishop.png"
#define WHITE_PAWN "./images/pieces/white/pawn.png"

#define BLACK_KING "./images/pieces/black/king.png"
#define BLACK_QUEEN "./images/pieces/black/queen.png"
#define BLACK_ROOK "./images/pieces/black/rook.png"
#define BLACK_KNIGHT "./images/pieces/black/knight.png"
#define BLACK_BISHOP "./images/pieces/black/bishop.png"
#define BLACK_PAWN "./images/pieces/black/pawn.png"

bool isRunning = 1;

struct Game{
    SDL_Window * window;
    SDL_Renderer * renderer;

};

struct Chess_Board{
    SDL_Surface *board;
    SDL_Texture *board_texture;
};

struct Pieces {
    SDL_FRect  king_posn;
    SDL_FRect  queen_posn[1+8];
    SDL_FRect  rook_posn[2+8];
    SDL_FRect  bishop_posn[2+8];
    SDL_FRect  knight_posn[2+8];
    SDL_FRect  pawn_posn[8];

    SDL_Surface *king;
    SDL_Surface *queen;
    SDL_Surface *rook;
    SDL_Surface *bishop;
    SDL_Surface *knight;
    SDL_Surface *pawn;

    SDL_Texture *king_texture;
    SDL_Texture *queen_texture;
    SDL_Texture *rook_texture;
    SDL_Texture *bishop_texture;
    SDL_Texture *knight_texture;
    SDL_Texture *pawn_texture;
};

struct Mouse_Click {
    int row;
    int col;
};

struct Show {
    bool  king[1];
    bool  queen[1+8];
    bool  rook[2+8];
    bool  bishop[2+8];
    bool  knight[2+8];
    bool  pawn[8];
};

struct King_Posn {
    int x;
    int y;
};

//Color Piece Piece_No

// Color = 0 => White

// Piece = 0 => King
// Piece = 1 => Queen
// Piece = 2 => Rook
// Piece = 3 => Knight
// Piece = 4 => Bishop
// Piece = 5 => Pawn

// Piece_No =  0

#define EMPTY -1

int position[8][8] = {
    {  120,   130,   140,   110,   100,   141,   131,   121},
    {  150,   151,   152,   153,   154,   155,   156,   157},

    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},

    {   50,    51,    52,    53,    54,    55,    56,    57},
    {   20,    30,    40,    10,     0,    41,    31,    21}
};

bool white_pawn_2_sq[8] = {1,1,1,1,1,1,1,1};
bool black_pawn_2_sq[8] = {1,1,1,1,1,1,1,1};

bool white_rook_castle[2] = {1,1};
bool black_rook_castle[2] = {1,1};

bool white_king_castle = 1;
bool black_king_castle = 1;

struct King_Posn white_king;
struct King_Posn black_king;

bool game_init(
    struct Game * game,
    struct Chess_Board * base,
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,

    struct King_Posn * white_king,
    struct King_Posn * black_king
){
    game -> window = SDL_CreateWindow(TITLE, SIZE, SIZE, 0);
    if (!game->window){
	fprintf(stderr, "Error Creating Window: %s\n", SDL_GetError());
	return 0;
    }

    game -> renderer = SDL_CreateRenderer(game->window, 0);
    if (!game->renderer){
	fprintf(stderr, "Error Creating Renderer: %s\n", SDL_GetError());
	return 0;
    }

    base->board = IMG_Load(BOARD_PATH);

    if (base->board) {
        base->board_texture = SDL_CreateTextureFromSurface(game->renderer, base->board);
    }

    white_king->x = 7;
    white_king->y = 4;

    black_king->x = 0;
    black_king->y = 4;

    // Positions
    white->king_posn      = (SDL_FRect){MARGIN+4*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    white->queen_posn[0]  = (SDL_FRect){MARGIN+3*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    white->rook_posn[0]   = (SDL_FRect){MARGIN+0*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    white->rook_posn[1]   = (SDL_FRect){MARGIN+7*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    white->knight_posn[0] = (SDL_FRect){MARGIN+1*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    white->knight_posn[1] = (SDL_FRect){MARGIN+6*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    white->bishop_posn[0] = (SDL_FRect){MARGIN+2*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    white->bishop_posn[1] = (SDL_FRect){MARGIN+5*CELL_SIZE, MARGIN+7*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    for (int i = 0; i < 8; i++) {
        white->pawn_posn[i] = (SDL_FRect){MARGIN+i*CELL_SIZE, MARGIN+6*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    }


    white_pieces->king[0] = 1;
    white_pieces->queen[0] = 1;

    white_pieces->bishop[0] = 1;
    white_pieces->bishop[1] = 1;

    white_pieces->knight[0] = 1;
    white_pieces->knight[1] = 1;

    white_pieces->rook[0] = 1;
    white_pieces->rook[1] = 1;

    for (int i = 0; i < 8; i++) {
        white_pieces->pawn[i] = 1;
    }


    black->king_posn      = (SDL_FRect){MARGIN+4*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    black->queen_posn[0]  = (SDL_FRect){MARGIN+3*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    black->rook_posn[0]   = (SDL_FRect){MARGIN+0*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    black->rook_posn[1]   = (SDL_FRect){MARGIN+7*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    black->knight_posn[0] = (SDL_FRect){MARGIN+1*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    black->knight_posn[1] = (SDL_FRect){MARGIN+6*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    black->bishop_posn[0] = (SDL_FRect){MARGIN+2*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    black->bishop_posn[1] = (SDL_FRect){MARGIN+5*CELL_SIZE, MARGIN+0*CELL_SIZE, CELL_SIZE, CELL_SIZE};

    // Pawns on row 1
    for (int i = 0; i < 8; i++) {
        black->pawn_posn[i] = (SDL_FRect){MARGIN+i*CELL_SIZE, MARGIN+1*CELL_SIZE, CELL_SIZE, CELL_SIZE};
    }

    black_pieces->king[0] = 1;
    black_pieces->queen[0] = 1;

    black_pieces->bishop[0] = 1;
    black_pieces->bishop[1] = 1;

    black_pieces->knight[0] = 1;
    black_pieces->knight[1] = 1;

    black_pieces->rook[0] = 1;
    black_pieces->rook[1] = 1;

    for (int i = 0; i < 8; i++) {
        black_pieces->pawn[i] = 1;
    }

    // King
    white->king = IMG_Load(WHITE_KING);
    if (white->king) {
        white->king_texture = SDL_CreateTextureFromSurface(game->renderer, white->king);
    }

    // Queen
    white->queen = IMG_Load(WHITE_QUEEN);
    if (white->queen) {
        white->queen_texture = SDL_CreateTextureFromSurface(game->renderer, white->queen);
    }

    // Rooks
    white->rook = IMG_Load(WHITE_ROOK);
    if (white->rook) {
        white->rook_texture = SDL_CreateTextureFromSurface(game->renderer, white->rook);
    }

    // Knights
    white->knight = IMG_Load(WHITE_KNIGHT);
    if (white->knight) {
        white->knight_texture = SDL_CreateTextureFromSurface(game->renderer, white->knight);
    }

    // Bishops
    white->bishop = IMG_Load(WHITE_BISHOP);
    if (white->bishop) {
        white->bishop_texture = SDL_CreateTextureFromSurface(game->renderer, white->bishop);
    }

    // Pawns
    white->pawn = IMG_Load(WHITE_PAWN);
    if (white->pawn) {
        white->pawn_texture = SDL_CreateTextureFromSurface(game->renderer, white->pawn);
    }


    // King
    black->king = IMG_Load(BLACK_KING);
    if (black->king) {
        black->king_texture = SDL_CreateTextureFromSurface(game->renderer, black->king);
    }

    // Queen
    black->queen = IMG_Load(BLACK_QUEEN);
    if (black->queen) {
        black->queen_texture = SDL_CreateTextureFromSurface(game->renderer, black->queen);
    }

    // Rook
    black->rook = IMG_Load(BLACK_ROOK);
    if (black->rook) {
        black->rook_texture = SDL_CreateTextureFromSurface(game->renderer, black->rook);
    }

    // Knight
    black->knight = IMG_Load(BLACK_KNIGHT);
    if (black->knight) {
        black->knight_texture = SDL_CreateTextureFromSurface(game->renderer, black->knight);
    }

    // Bishop
    black->bishop = IMG_Load(BLACK_BISHOP);
    if (black->bishop) {
        black->bishop_texture = SDL_CreateTextureFromSurface(game->renderer, black->bishop);
    }

    // Pawn
    black->pawn = IMG_Load(BLACK_PAWN);
    if (black->pawn) {
        black->pawn_texture = SDL_CreateTextureFromSurface(game->renderer, black->pawn);
    }

    return 1;
}

void EXIT(struct Game * game, struct Chess_Board * base, struct Pieces * white, struct Pieces * black){
    if (game->renderer){
        SDL_DestroyRenderer(game->renderer);
        game -> renderer = NULL;
    }

    if (game->window){
        SDL_DestroyWindow(game->window);
        game -> window = NULL;
    }

    if (base->board){
        SDL_DestroySurface(base->board);
        base -> board = NULL;
    }
    if (base->board_texture){
        SDL_DestroyTexture(base->board_texture);
        base -> board_texture = NULL;
    }

    if (white->king){
        SDL_DestroySurface(white->king);
        white -> king = NULL;
    }
    if (white->king_texture){
        SDL_DestroyTexture(white->king_texture);
        white -> king_texture = NULL;
    }
    // Queen
    if (white->queen) {
        SDL_DestroySurface(white->queen);
        white->queen = NULL;
    }
    if (white->queen_texture) {
        SDL_DestroyTexture(white->queen_texture);
        white->queen_texture = NULL;
    }

    // Rook
    if (white->rook) {
        SDL_DestroySurface(white->rook);
        white->rook = NULL;
    }
    if (white->rook_texture) {
        SDL_DestroyTexture(white->rook_texture);
        white->rook_texture = NULL;
    }

    // Knight
    if (white->knight) {
        SDL_DestroySurface(white->knight);
        white->knight = NULL;
    }
    if (white->knight_texture) {
        SDL_DestroyTexture(white->knight_texture);
        white->knight_texture = NULL;
    }

    // Bishop
    if (white->bishop) {
        SDL_DestroySurface(white->bishop);
        white->bishop = NULL;
    }
    if (white->bishop_texture) {
        SDL_DestroyTexture(white->bishop_texture);
        white->bishop_texture = NULL;
    }

    // Pawn
    if (white->pawn) {
        SDL_DestroySurface(white->pawn);
        white->pawn = NULL;
    }
    if (white->pawn_texture) {
        SDL_DestroyTexture(white->pawn_texture);
        white->pawn_texture = NULL;
    }



    // King
    if (black->king) {
        SDL_DestroySurface(black->king);
        black->king = NULL;
    }
    if (black->king_texture) {
        SDL_DestroyTexture(black->king_texture);
        black->king_texture = NULL;
    }

    // Queen
    if (black->queen) {
        SDL_DestroySurface(black->queen);
        black->queen = NULL;
    }
    if (black->queen_texture) {
        SDL_DestroyTexture(black->queen_texture);
        black->queen_texture = NULL;
    }

    // Rook
    if (black->rook) {
        SDL_DestroySurface(black->rook);
        black->rook = NULL;
    }
    if (black->rook_texture) {
        SDL_DestroyTexture(black->rook_texture);
        black->rook_texture = NULL;
    }

    // Knight
    if (black->knight) {
        SDL_DestroySurface(black->knight);
        black->knight = NULL;
    }
    if (black->knight_texture) {
        SDL_DestroyTexture(black->knight_texture);
        black->knight_texture = NULL;
    }

    // Bishop
    if (black->bishop) {
        SDL_DestroySurface(black->bishop);
        black->bishop = NULL;
    }
    if (black->bishop_texture) {
        SDL_DestroyTexture(black->bishop_texture);
        black->bishop_texture = NULL;
    }

    // Pawn
    if (black->pawn) {
        SDL_DestroySurface(black->pawn);
        black->pawn = NULL;
    }
    if (black->pawn_texture) {
        SDL_DestroyTexture(black->pawn_texture);
        black->pawn_texture = NULL;
    }

    SDL_Quit();
}

void CHESS(struct Game * game, struct Chess_Board * base, struct Pieces * white, struct Pieces * black, struct Show * white_pieces, struct Show * black_pieces){
    SDL_RenderClear(game->renderer);

    SDL_RenderTexture(game->renderer, base->board_texture, NULL, NULL);

    // King and queen
    SDL_RenderTexture(game->renderer, white->king_texture, nullptr, &(white->king_posn));

    for (int i=0; i<9; i++){
        if (white_pieces->queen[i]){
            SDL_RenderTexture(game->renderer, white->queen_texture, nullptr, &(white->queen_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (white_pieces->rook[i]){
            SDL_RenderTexture(game->renderer, white->rook_texture, nullptr, &(white->rook_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (white_pieces->knight[i]){
            SDL_RenderTexture(game->renderer, white->knight_texture, nullptr, &(white->knight_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (white_pieces->bishop[i]){
            SDL_RenderTexture(game->renderer, white->bishop_texture, nullptr, &(white->bishop_posn[i]));
        }
    }

    // Pawns
    for (int i = 0; i < 8; i++) {
        if (white_pieces->pawn[i]){
            SDL_RenderTexture(game->renderer, white->pawn_texture, nullptr, &(white->pawn_posn[i]));
        }
    }


    SDL_RenderTexture(game->renderer, black->king_texture, nullptr, &(black->king_posn));

    for (int i=0; i<9; i++){
        if (black_pieces->queen[i]){
            SDL_RenderTexture(game->renderer, black->queen_texture, nullptr, &(black->queen_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (black_pieces->rook[i]){
            SDL_RenderTexture(game->renderer, black->rook_texture, nullptr, &(black->rook_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (black_pieces->knight[i]){
            SDL_RenderTexture(game->renderer, black->knight_texture, nullptr, &(black->knight_posn[i]));
        }
    }

    for (int i=0; i<10; i++){
        if (black_pieces->bishop[i]){
            SDL_RenderTexture(game->renderer, black->bishop_texture, nullptr, &(black->bishop_posn[i]));
        }
    }

    // Pawns
    for (int i = 0; i < 8; i++) {
        if (black_pieces->pawn[i]){
            SDL_RenderTexture(game->renderer, black->pawn_texture, nullptr, &(black->pawn_posn[i]));
        }
    }

}


bool King_Safe(
    int (* position)[8],
    int color,

    int king_x,
    int king_y
){
    for (int i=king_x+1; i<8; i++){
        if (position[i][king_y]!=EMPTY){
            if (position[i][king_y]/100==color && (position[i][king_y]/10)%10==0) continue;
            if ((((position[i][king_y]/10)%10==1 && (position[i][king_y]/100)==1-color) || ((position[i][king_y]/10)%10==2 && (position[i][king_y]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_x-1; i>-1; i--){
        if (position[i][king_y]!=EMPTY){
            if (position[i][king_y]/100==color && (position[i][king_y]/10)%10==0) continue;
            if (position[i][king_y]!=EMPTY && (((position[i][king_y]/10)%10==1 && (position[i][king_y]/100)==1-color) || ((position[i][king_y]/10)%10==2 && (position[i][king_y]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_y+1; i<8; i++){
        if (position[king_x][i]!=EMPTY){
            if (position[king_x][i]/100==color && (position[king_x][i]/10)%10==0) continue;
            if (position[king_x][i]!=EMPTY && (((position[king_x][i]/10)%10==1 && (position[king_x][i]/100)==1-color) || ((position[king_x][i]/10)%10==2 && (position[king_x][i]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_y-1; i>-1; i--){
        if (position[king_x][i]!=EMPTY){
            if (position[king_x][i]/100==color && (position[king_x][i]/10)%10==0) continue;
            if (position[king_x][i]!=EMPTY && (((position[king_x][i]/10)%10==1 && (position[king_x][i]/100)==1-color) || ((position[king_x][i]/10)%10==2 && (position[king_x][i]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }


    switch (color){
        case 0:
            if ((king_x-1>-1 && king_y+1<8) && position[king_x-1][king_y+1]!=EMPTY && ((position[king_x-1][king_y+1]/10)%10==5 && (position[king_x-1][king_y+1]/100)==1-color)){
                return 0;
            }
            if ((king_x-1>-1 && king_y-1>-1) && position[king_x-1][king_y-1]!=EMPTY && ((position[king_x-1][king_y-1]/10)%10==5 && (position[king_x-1][king_y-1]/100)==1-color)) {
                return 0;
            }
            break;

        case 1:
            if ((king_x+1<8 && king_y+1<8) && position[king_x+1][king_y+1]!=EMPTY && ((position[king_x+1][king_y+1]/10)%10==5 && (position[king_x+1][king_y+1]/100)==1-color)) {
                return 0;
            }
            if ((king_x+1<8 && king_y-1>-1) && position[king_x+1][king_y-1]!=EMPTY && ((position[king_x+1][king_y-1]/10)%10==5 && (position[king_x+1][king_y-1]/100)==1-color)) {
                return 0;
            }
            break;
    }


    for (int i=king_x+1, j=king_y+1; i<8 && j<8; i++, j++){
        if (position[i][j]!=EMPTY){
            if (position[i][j]/100==color && (position[i][j]/10)%10==0) continue;
            if ((((position[i][j]/10)%10==1 && (position[i][j]/100)==1-color) || ((position[i][j]/10)%10==4 && (position[i][j]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_x-1, j=king_y+1; i>-1 && j<8; i--, j++){
        if (position[i][j]!=EMPTY){
            if (position[i][j]/100==color && (position[i][j]/10)%10==0) continue;
            if ((((position[i][j]/10)%10==1 && (position[i][j]/100)==1-color) || ((position[i][j]/10)%10==4 && (position[i][j]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_x-1, j=king_y-1; i>-1 && j>-1; i--, j--){
        if (position[i][j]!=EMPTY){
            if (position[i][j]/100==color && (position[i][j]/10)%10==0) continue;
            if ((((position[i][j]/10)%10==1 && (position[i][j]/100)==1-color) || ((position[i][j]/10)%10==4 && (position[i][j]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }
    for (int i=king_x+1, j=king_y-1; i<8 && j>-1; i++, j--){
        if (position[i][j]!=EMPTY){
            if (position[i][j]/100==color && (position[i][j]/10)%10==0) continue;
            if ((((position[i][j]/10)%10==1 && (position[i][j]/100)==1-color) || ((position[i][j]/10)%10==4 && (position[i][j]/100)==1-color))){
                return 0;
            }
            else break;
        }
    }

    if (king_x+2<8 && king_y+1<8){
        if ((position[king_x+2][king_y+1]/10)%10==3 && (position[king_x+2][king_y+1]/100)==1-color) return 0;
    }
    if (king_x+2<8 && king_y-1>=0){
        if ((position[king_x+2][king_y-1]/10)%10==3 && (position[king_x+2][king_y-1]/100)==1-color) return 0;
    }
    if (king_x-2>=0 && king_y+1<8){
        if ((position[king_x-2][king_y+1]/10)%10==3 && (position[king_x-2][king_y+1]/100)==1-color) return 0;
    }
    if (king_x-2>=0 && king_y-1>=0){
        if ((position[king_x-2][king_y-1]/10)%10==3 && (position[king_x-2][king_y-1]/100)==1-color) return 0;
    }
    if (king_x+1<8 && king_y+2<8){
        if ((position[king_x+1][king_y+2]/10)%10==3 && (position[king_x+1][king_y+2]/100)==1-color) return 0;
    }
    if (king_x+1<8 && king_y-2>=0){
        if ((position[king_x+1][king_y-2]/10)%10==3 && (position[king_x+1][king_y-2]/100)==1-color) return 0;
    }
    if (king_x-1>=0 && king_y+2<8){
        if ((position[king_x-1][king_y+2]/10)%10==3 && (position[king_x-1][king_y+2]/100)==1-color) return 0;
    }
    if (king_x-1>=0 && king_y-2>=0){
        if ((position[king_x-1][king_y-2]/10)%10==3 && (position[king_x-1][king_y-2]/100)==1-color) return 0;
    }

    return 1;
}


// 1. checkmate function is incomplete
// 2. does not check if there is a move that covers king
// 3. checks if there is a square where king can go to safely
//      but there is also another way in which another piece can come in front and cover the king from check
bool Checkmate(
    int (* position)[8],
    int color,

    int king_x,
    int king_y
){
    bool out = 1;

    for (int i=-1; i<=1; i++){
        for (int j=-1; j<=1; j++) {
            if (king_x+i<8 && king_x+i>-1 && king_y+j<8 && king_y+j>-1){
                out = out && !King_Safe(position, color, king_x+i, king_y+j);
            }
        }
    }

    return out;
}


bool Pawn(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_pawn,
    struct Mouse_Click selected_square,
    bool * white_pawn_2_sq,
    bool * black_pawn_2_sq,

    struct King_Posn * white_king,
    struct King_Posn * black_king
){

    int x = selected_pawn.row;
    int y = selected_pawn.col;

    int code_i = position[x][y];

    int color = (position[x][y])/100;
    int pawn_no = (position[x][y])%10;

    int sign = (color) ? 1 : -1;

    int X = selected_square.row;
    int Y = selected_square.col;

    int code_f = position[X][Y];

    int king_x = (color) ? black_king->x : white_king->x;
    int king_y = (color) ? black_king->y : white_king->y;


    bool can_move_2_sq = (color) ? black_pawn_2_sq[pawn_no] : white_pawn_2_sq[pawn_no];

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8 && X!=x){


        if ((X-x == 2*sign && can_move_2_sq && position[X][Y] == EMPTY && Y==y && position[x+sign][y] == EMPTY) || (X-x == sign && Y==y && position[X][Y] == EMPTY)){
            position[X][Y] = position[x][y];
            position[x][y] = EMPTY;

            if (!King_Safe(position, color, king_x, king_y)) {
                position[x][y]=code_i;
                position[X][Y]=code_f;
                return 0;
            }

            if (color){
                black->pawn_posn[pawn_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }
            else{
                white->pawn_posn[pawn_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }

            if (color){
                black_pawn_2_sq[pawn_no] = 0;
            }
            else{
                white_pawn_2_sq[pawn_no] = 0;
            }



            return 1;
        }
        else if (X-x == sign && (Y==y+1||Y==y-1) && position[X][Y] != EMPTY) {
            int captured_piece = (position[X][Y]/10)%10;
            int captured_piece_no = (position[X][Y])%10;

            if (captured_piece==0 || position[X][Y]/100 == color){
                return 0;
            }
            else{
                position[X][Y] = position[x][y];
                position[x][y] = EMPTY;

                if (!King_Safe(position, color, king_x, king_y)) {
                    position[x][y]=code_i;
                    position[X][Y]=code_f;
                    return 0;
                }

                if (color){
                    switch (captured_piece){
                        case 1:
                            white_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            white_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            white_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            white_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            white_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }
                else{
                    switch (captured_piece){
                        case 1:
                            black_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            black_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            black_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            black_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            black_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }




                if (color){
                    black->pawn_posn[pawn_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                else{
                    white->pawn_posn[pawn_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }

                if (color){
                    black_pawn_2_sq[pawn_no] = 0;
                }
                else{white_pawn_2_sq[pawn_no] = 0;}

                return 1;
            }
        }
    }

    return 0;
}


bool Knight(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_knight,
    struct Mouse_Click selected_square,

    struct King_Posn * white_king,
    struct King_Posn * black_king
){

    int x = selected_knight.row;
    int y = selected_knight.col;

    int code_i = position[x][y];

    int color = (position[x][y])/100;
    int knight_no = (position[x][y])%10;

    int X = selected_square.row;
    int Y = selected_square.col;

    int code_f = position[X][Y];

    int king_x = (color) ? black_king->x : white_king->x;
    int king_y = (color) ? black_king->y : white_king->y;

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8){

        if ((((X-x == 2 || X-x ==-2) && (Y-y == 1 || Y-y == -1)) || ((X-x == 1 || X-x ==-1) && (Y-y == 2|| Y-y == -2))) && position[X][Y] == EMPTY){
            position[selected_square.row][selected_square.col] = position[x][y];
            position[x][y] = EMPTY;

            if (!King_Safe(position, color, king_x, king_y)) {
                position[x][y]=code_i;
                position[X][Y]=code_f;
                return 0;
            }

            if (color){
                black->knight_posn[knight_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }
            else{
                white->knight_posn[knight_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }

            return 1;
        }
        else if (((X-x == 2 || X-x ==-2) && (Y-y == 1 || Y-y == -1)) || ((X-x == 1 || X-x ==-1) && (Y-y == 2|| Y-y == -2)) && position[X][Y] != EMPTY) {
            int captured_piece = (position[X][Y]/10)%10;
            int captured_piece_no = (position[X][Y])%10;

            if (captured_piece==0 || position[X][Y]/100 == color){
                return 0;
            }
            else{
                position[X][Y] = position[x][y];
                position[x][y] = EMPTY;

                if (!King_Safe(position, color, king_x, king_y)) {
                    position[x][y]=code_i;
                    position[X][Y]=code_f;
                    return 0;
                }

                if (color){
                    switch (captured_piece){
                        case 1:
                            white_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            white_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            white_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            white_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            white_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }
                else{
                    switch (captured_piece){
                        case 1:
                            black_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            black_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            black_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            black_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            black_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }




                if (color){
                    black->knight_posn[knight_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                else{
                    white->knight_posn[knight_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                return 1;
            }
        }
    }

    return 0;
}


bool Bishop(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_bishop,
    struct Mouse_Click selected_square,

    struct King_Posn * white_king,
    struct King_Posn * black_king
){

    int x = selected_bishop.row;
    int y = selected_bishop.col;

    int code_i = position[x][y];

    int color = (position[x][y])/100;
    int bishop_no = (position[x][y])%10;

    int X = selected_square.row;
    int Y = selected_square.col;

    int code_f = position[X][Y];

    int sign_x = (X>x) ? 1 : -1;
    int sign_y = (Y>y) ? 1 : -1;

    int king_x = (color) ? black_king->x : white_king->x;
    int king_y = (color) ? black_king->y : white_king->y;

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8){

        int a=x+sign_x;
        int b=y+sign_y;

        bool road_clear = 1;

        while (a!=X && b!=Y){
            if(position[a][b] != EMPTY){
                road_clear = 0;
                break;
            }
            a+=sign_x;
            b+=sign_y;
        }

        if (((X-x == Y-y || X-x == y-Y) && road_clear) && position[X][Y] == EMPTY){
            position[selected_square.row][selected_square.col] = position[x][y];
            position[x][y] = EMPTY;

            if (!King_Safe(position, color, king_x, king_y)) {
                position[x][y]=code_i;
                position[X][Y]=code_f;
                return 0;
            }

            if (color){
                black->bishop_posn[bishop_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }
            else{
                white->bishop_posn[bishop_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }

            return 1;
        }
        else if (((X-x == Y-y || X-x == y-Y) && road_clear) && position[X][Y] != EMPTY) {
            int captured_piece = (position[X][Y]/10)%10;
            int captured_piece_no = (position[X][Y])%10;

            if (captured_piece==0 || position[X][Y]/100 == color){
                return 0;
            }
            else{

                position[X][Y] = position[x][y];
                position[x][y] = EMPTY;

                if (!King_Safe(position, color, king_x, king_y)) {
                    position[x][y]=code_i;
                    position[X][Y]=code_f;
                    return 0;
                }

                if (color){
                    switch (captured_piece){
                        case 1:
                            white_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            white_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            white_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            white_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            white_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }
                else{
                    switch (captured_piece){
                        case 1:
                            black_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            black_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            black_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            black_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            black_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }

                if (color){
                    black->bishop_posn[bishop_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                else{
                    white->bishop_posn[bishop_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                return 1;
            }
        }
    }

    return 0;
}


bool Rook(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_rook,
    struct Mouse_Click selected_square,

    bool * white_rook_castle,
    bool * black_rook_castle,

    struct King_Posn * white_king,
    struct King_Posn * black_king
){

    int x = selected_rook.row;
    int y = selected_rook.col;

    int code_i = position[x][y];

    int color = (position[x][y])/100;
    int rook_no = (position[x][y])%10;

    int X = selected_square.row;
    int Y = selected_square.col;

    int code_f = position[X][Y];

    int sign_x;
    int sign_y;

    int king_x = (color) ? black_king->x : white_king->x;
    int king_y = (color) ? black_king->y : white_king->y;

    if (X-x == 0){
        sign_x = 0;
        sign_y = (Y>y) ? 1 : -1;
    }
    else{
        sign_x = (X>x) ? 1 : -1;
        sign_y = 0;
    }

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8){

        int a=x+sign_x;
        int b=y+sign_y;

        bool road_clear = 1;

        while (a!=X || b!=Y){

            if(position[a][b] != EMPTY){
                road_clear = 0;
                break;
            }
            a+=sign_x;
            b+=sign_y;
        }

        if (((X-x == 0 || Y-y == 0) && road_clear) && position[X][Y] == EMPTY){
            position[selected_square.row][selected_square.col] = position[x][y];
            position[x][y] = EMPTY;

            if (!King_Safe(position, color, king_x, king_y)) {
                position[x][y]=code_i;
                position[X][Y]=code_f;
                return 0;
            }

            if (color){
                black->rook_posn[rook_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                if (rook_no<2) black_rook_castle[rook_no] = 0;
            }
            else{
                white->rook_posn[rook_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                if (rook_no<2) white_rook_castle[rook_no] = 0;
            }

            return 1;
        }
        else if (((X-x == 0 || Y-y == 0) && road_clear) && position[X][Y] != EMPTY) {
            int captured_piece = (position[X][Y]/10)%10;
            int captured_piece_no = (position[X][Y])%10;



            if (captured_piece==0 || position[X][Y]/100 == color){
                return 0;
            }
            else{
                position[X][Y] = position[x][y];
                position[x][y] = EMPTY;

                if (!King_Safe(position, color, king_x, king_y)) {
                    position[x][y]=code_i;
                    position[X][Y]=code_f;
                    return 0;
                }

                if (color){
                    switch (captured_piece){
                        case 1:
                            white_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            white_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            white_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            white_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            white_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }
                else{
                    switch (captured_piece){
                        case 1:
                            black_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            black_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            black_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            black_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            black_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }


                if (color){
                    if (rook_no<2) black_rook_castle[rook_no] = 0;
                    black->rook_posn[rook_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                else{
                    if (rook_no<2) black_rook_castle[rook_no] = 0;
                    white->rook_posn[rook_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                return 1;
            }
        }
    }

    return 0;
}


bool Queen(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_queen,
    struct Mouse_Click selected_square,

    struct King_Posn * white_king,
    struct King_Posn * black_king

){

    int x = selected_queen.row;
    int y = selected_queen.col;

    int code_i = position[x][y];

    int color = (position[x][y])/100;
    int queen_no = (position[x][y])%10;

    int X = selected_square.row;
    int Y = selected_square.col;

    int code_f = position[X][Y];

    int sign_x;
    int sign_y;

    int king_x = (color) ? black_king->x : white_king->x;
    int king_y = (color) ? black_king->y : white_king->y;

    if (x==X && y!=Y){
        sign_x = 0;
        sign_y = (Y>y) ? 1 : -1;
    }
    else if (y==Y && x!=X) {
        sign_x = (X>x) ? 1 : -1;
        sign_y = 0;
    }
    else {
        sign_x = (X>x) ? 1 : -1;
        sign_y = (Y>y) ? 1 : -1;
    }

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8){

        int a=x+sign_x;
        int b=y+sign_y;

        bool road_clear = 1;

        while (a!=X || b!=Y){

            if(position[a][b] != EMPTY){
                road_clear = 0;
                break;
            }
            a+=sign_x;
            b+=sign_y;
        }

        if ((((X-x == 0 || Y-y == 0) || (X-x == Y-y || X-x == y-Y)) && road_clear) && position[X][Y] == EMPTY){
            position[selected_square.row][selected_square.col] = position[x][y];
            position[x][y] = EMPTY;

            if (!King_Safe(position, color, king_x, king_y)) {
                position[x][y]=code_i;
                position[X][Y]=code_f;
                return 0;
            }

            if (color){
                black->queen_posn[queen_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }
            else{
                white->queen_posn[queen_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
            }

            return 1;
        }
        else if ((((X-x == 0 || Y-y == 0) || (X-x == Y-y || X-x == y-Y)) && road_clear) && position[X][Y] != EMPTY) {


            int captured_piece = (position[X][Y]/10)%10;
            int captured_piece_no = (position[X][Y])%10;


            if (captured_piece==0 || position[X][Y]/100 == color){
                return 0;
            }
            else{
                position[X][Y] = position[x][y];
                position[x][y] = EMPTY;

                if (!King_Safe(position, color, king_x, king_y)) {
                    position[x][y]=code_i;
                    position[X][Y]=code_f;
                    return 0;
                }

                if (color){
                    switch (captured_piece){
                        case 1:
                            white_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            white_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            white_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            white_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            white_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }
                else{
                    switch (captured_piece){
                        case 1:
                            black_pieces->queen[captured_piece_no] = 0;
                            break;
                        case 2:
                            black_pieces->rook[captured_piece_no] = 0;
                            break;
                        case 3:
                            black_pieces->knight[captured_piece_no] = 0;
                            break;
                        case 4:
                            black_pieces->bishop[captured_piece_no] = 0;
                            break;
                        case 5:
                            black_pieces->pawn[captured_piece_no] = 0;
                            break;
                    }
                }


                if (color){
                    black->queen_posn[queen_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                else{
                    white->queen_posn[queen_no] = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                }
                return 1;
            }
        }
    }

    return 0;
}


bool King(
    int (* position)[8],
    struct Pieces * white,
    struct Pieces * black,
    struct Show * white_pieces,
    struct Show * black_pieces,
    struct Mouse_Click selected_king,
    struct Mouse_Click selected_square,

    bool * white_king_castle,
    bool * black_king_castle,

    struct King_Posn * white_king,
    struct King_Posn * black_king

){

    int x = selected_king.row;
    int y = selected_king.col;

    int color = (position[x][y])/100;

    int X = selected_square.row;
    int Y = selected_square.col;

    bool king_in_nbhd = 0;

    if (x>=0 && x<8 && y>=0 && y<8 && X>=0 && X<8 && Y>=0 && Y<8){

        if ((X==x+1 || X==x-1 || X==x) && (Y==y+1 || Y==y-1 || Y==y) && !(X==x && Y==y)){
            for (int i=-1; i<=1; i++){
                for (int j=-1; j<=1; j++){
                    if((X+i==x && Y+j==y) || (X+i == -1 || Y+j==-1 || X+i==8 || Y+j==8)) continue;

                    printf("(%d, %d)\n\n", X+i, Y+j);

                    if ((position[X+i][Y+j]/10)%10 == 0 && position[X+i][Y+j] != EMPTY){
                        printf("yo\n\n");
                        king_in_nbhd = 1;
                        return 0;
                    }
                }
            }

            if (King_Safe(position, color, X, Y)){

                if (position[X][Y] == EMPTY){
                    position[selected_square.row][selected_square.col] = position[x][y];
                    position[x][y] = EMPTY;

                    if (color){
                        *black_king_castle = 0;
                        black->king_posn = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                        black_king->x = X;
                        black_king->y = Y;
                    }
                    else{
                        *white_king_castle = 0;
                        white->king_posn = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                        white_king->x = X;
                        white_king->y = Y;
                    }

                    return 1;
                }
                else if (position[X][Y] != EMPTY) {
                    int captured_piece = (position[X][Y]/10)%10;
                    int captured_piece_no = (position[X][Y])%10;

                    if (captured_piece==0 || position[X][Y]/100 == color){
                        return 0;
                    }
                    else{

                        if (color){
                            switch (captured_piece){
                                case 1:
                                    white_pieces->queen[captured_piece_no] = 0;
                                    break;
                                case 2:
                                    white_pieces->rook[captured_piece_no] = 0;
                                    break;
                                case 3:
                                    white_pieces->knight[captured_piece_no] = 0;
                                    break;
                                case 4:
                                    white_pieces->bishop[captured_piece_no] = 0;
                                    break;
                                case 5:
                                    white_pieces->pawn[captured_piece_no] = 0;
                                    break;
                            }
                        }
                        else{
                            switch (captured_piece){
                                case 1:
                                    black_pieces->queen[captured_piece_no] = 0;
                                    break;
                                case 2:
                                    black_pieces->rook[captured_piece_no] = 0;
                                    break;
                                case 3:
                                    black_pieces->knight[captured_piece_no] = 0;
                                    break;
                                case 4:
                                    black_pieces->bishop[captured_piece_no] = 0;
                                    break;
                                case 5:
                                    black_pieces->pawn[captured_piece_no] = 0;
                                    break;
                            }
                        }

                        position[X][Y] = position[x][y];
                        position[x][y] = EMPTY;


                        if (color){
                            *black_king_castle = 0;
                            black->king_posn = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                            black_king->x = X;
                            black_king->y = Y;
                        }
                        else{
                            *white_king_castle = 0;
                            white->king_posn = (SDL_FRect){MARGIN+Y*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                            white_king->x = X;
                            white_king->y = Y;
                        }
                        return 1;
                    }
                }
                else return 0;
            }

        }
        else {
            printf("king status = %d\n", (!King_Safe(position, color, x, y)));
            if (X!=x || (!King_Safe(position, color, x, y)) || !((position[X][Y]/10)%10 == 2 && position[X][Y]/100 == color && position[X][Y] != EMPTY)) return 0;

            bool can_rook_castle = 0;

            bool can_king_castle = 0;

            int rook_no = position[X][Y]%10;

            bool path_is_not_under_attack = 1; // temporary

            int sign_y = (Y>y) ? 1 : -1;

            for (int i=y+sign_y; i!=y+3*sign_y; i+=sign_y){
                if (position[X][i]!=EMPTY || !King_Safe(position, color, X, i)){
                    return 0;
                }
            }


            switch (color) {
                case 0:
                    can_rook_castle = (rook_no<2) ? white_rook_castle[rook_no] : 0;
                    can_king_castle = *white_king_castle;

                    if (!can_rook_castle || !can_king_castle) return 0;

                    break;
                case 1:
                    can_king_castle = *black_king_castle;
                    can_rook_castle = (rook_no<2) ? black_rook_castle[rook_no] : 0;

                    if (!can_rook_castle || !can_king_castle) return 0;

                    break;
            }

            if (path_is_not_under_attack){

                position[x][y+sign_y] = position[X][Y];
                position[x][y+2*sign_y] = position[x][y];

                position[X][Y] = EMPTY;
                position[x][y] = EMPTY;

                if (color){
                    *black_king_castle = 0;
                    black_rook_castle[rook_no] = 0;
                    black->king_posn = (SDL_FRect){MARGIN+(y+2*sign_y)*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                    black->rook_posn[rook_no] = (SDL_FRect){MARGIN+(y+sign_y)*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                    black_king->x = X;
                    black_king->y = y+2*sign_y;

                }
                else{
                    *white_king_castle = 0;
                    white_rook_castle[rook_no] = 0;
                    white->king_posn = (SDL_FRect){MARGIN+(y+2*sign_y)*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};
                    white->rook_posn[rook_no] = (SDL_FRect){MARGIN+(y+sign_y)*CELL_SIZE, MARGIN+X*CELL_SIZE, CELL_SIZE, CELL_SIZE};

                    white_king->x = X;
                    white_king->y = y+2*sign_y;
                }

                return 1;
            }
            return 0;
        }

    }

    return 0;
}


int Piece_To_Move(int position[8][8], struct Mouse_Click selected_piece){
    int x = selected_piece.row;
    int y = selected_piece.col;

    if (position[x][y]!=EMPTY) return (position[x][y]/10)%10;
    else -1;
}

bool Move(
        int (* position)[8],
        struct Pieces * white,
        struct Pieces * black,
        struct Show * white_pieces,
        struct Show * black_pieces,
        struct Mouse_Click selected_piece,
        struct Mouse_Click selected_square,
        bool * white_pawn_2_sq,
        bool * black_pawn_2_sq,

        bool * white_king_castle,
        bool * black_king_castle,

        bool * white_rook_castle,
        bool * black_rook_castle,

        struct King_Posn * white_king,
        struct King_Posn * black_king
){
    int selected = Piece_To_Move(position, selected_piece);

    bool out = 0;

    switch (selected){
        case 0:
            out = King(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_king_castle, black_king_castle, white_king, black_king);
            break;
        case 1:
            out = Queen(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_king, black_king);
            break;
        case 2:
            out = Rook(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_rook_castle, black_rook_castle, white_king, black_king);
            break;
        case 3:
            out = Knight(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_king, black_king);
            break;
        case 4:
            out = Bishop(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_king, black_king);
            break;
        case 5:
            out = Pawn(position, white, black, white_pieces, black_pieces, selected_piece, selected_square, white_pawn_2_sq, black_pawn_2_sq, white_king, black_king);
            break;
    }

    return out;
}


int main(int argc, char *argv[]){
	(void)argc;
    (void)argv;

    //system("clear");

    struct Game game = {0};

    struct Chess_Board base = {0};

    struct Pieces white = {0};
    struct Pieces black = {0};

    struct Show white_pieces = {0};
    struct Show black_pieces = {0};

    struct Mouse_Click selected_piece;
    struct Mouse_Click selected_square;

    selected_piece.row = -1;
    selected_piece.col = -1;

    selected_square.row = -1;
    selected_square.col = -1;

    bool piece_selected = 0;
    bool square_selected = 0;

    bool white_king_ok = 1;
    bool black_king_ok = 1;

    if (!game_init(&game, &base, &white, &black, &white_pieces, &black_pieces, &white_king, &black_king)){
        return 1;
    }

    SDL_SetRenderDrawBlendMode(game.renderer, SDL_BLENDMODE_BLEND);

    SDL_Event event;
    const bool* state = SDL_GetKeyboardState(NULL);

    while (isRunning){

    	while (SDL_PollEvent(&event)){

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    if (!piece_selected){
                        selected_piece.row = (int)((event.button.y-MARGIN)/CELL_SIZE + 1)-1;
                        selected_piece.col = (int)((event.button.x-MARGIN)/CELL_SIZE + 1)-1;

                        if ((selected_piece.row != -1 && selected_piece.col != -1 && selected_piece.row != 8 && selected_piece.col != 8) && position[selected_piece.row][selected_piece.col]!=EMPTY) {
                            piece_selected = 1;
                        }
                        else {
                            selected_piece.row = -1;
                            selected_piece.col = -1;

                            selected_square.row = -1;
                            selected_square.col = -1;

                            piece_selected = 0;
                            square_selected = 0;
                        }
                    }
                    else if (!square_selected) {
                        selected_square.row = (int)((event.button.y-MARGIN)/CELL_SIZE + 1)-1;
                        selected_square.col = (int)((event.button.x-MARGIN)/CELL_SIZE + 1)-1;

                        if ((selected_square.row != -1 && selected_square.col != -1 && selected_square.row != 8 && selected_square.col != 8) && !(selected_piece.row==selected_square.row && selected_square.col==selected_piece.col)) {
                            square_selected = 1;
                        }
                        else {
                            selected_piece.row = -1;
                            selected_piece.col = -1;

                            selected_square.row = -1;
                            selected_square.col = -1;

                            piece_selected = 0;
                            square_selected = 0;
                        }
                    }
                }
            }

       	    if (event.type == SDL_EVENT_QUIT){
              		isRunning = 0;
       	    }
       	    else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED){
          		EXIT(&game, &base, &white, &black);
          		isRunning = 0;
          		return 0;
       	    }
        }

        CHESS(&game, &base, &white, &black, &white_pieces, &black_pieces);

        SDL_FRect rect = { CELL_SIZE*(selected_piece.col)+MARGIN, CELL_SIZE*(selected_piece.row)+MARGIN, CELL_SIZE, CELL_SIZE };

        SDL_SetRenderDrawColor(game.renderer, 0, 0, 0, 255*0.5);
        SDL_RenderFillRect(game.renderer, &rect);


        if (!white_king_ok){
            SDL_FRect white_king_posn = { MARGIN + CELL_SIZE*white_king.y, MARGIN + CELL_SIZE*white_king.x, CELL_SIZE, CELL_SIZE };
            SDL_SetRenderDrawColor(game.renderer, 255, 0, 0, 255*0.5);
            SDL_RenderFillRect(game.renderer, &white_king_posn);
        }

        if (!black_king_ok){
            SDL_FRect black_king_posn = { MARGIN + CELL_SIZE*black_king.y, MARGIN + CELL_SIZE*black_king.x, CELL_SIZE, CELL_SIZE };
            SDL_SetRenderDrawColor(game.renderer, 255, 0, 0, 255*0.5);
            SDL_RenderFillRect(game.renderer, &black_king_posn);
        }

        SDL_RenderPresent(game.renderer);

        printf("Piece (%d, %d), Square (%d, %d)\n\n", selected_piece.row, selected_piece.col, selected_square.row, selected_square.col);

        if (Move(position, &white, &black, &white_pieces, &black_pieces, selected_piece, selected_square, white_pawn_2_sq, black_pawn_2_sq, &white_king_castle, &black_king_castle, white_rook_castle, black_rook_castle, &white_king, &black_king)){

            white_king_ok = King_Safe(position, 0, white_king.x, white_king.y);
            black_king_ok = King_Safe(position, 1, black_king.x, black_king.y);

            printf("White in check = %d\n", !white_king_ok);
            printf("Black in check = %d\n\n\n", !black_king_ok);


            for (int row=0; row<8; row++){
                for (int col=0; col<8; col++) {
                    printf("%3d ", position[row][col]);
                }
                printf("\n");
            }

            printf("\n");

            selected_piece.row = -1;
            selected_piece.col = -1;

            selected_square.row = -1;
            selected_square.col = -1;

            piece_selected = 0;
            square_selected = 0;


        }

        else {

            if (selected_piece.row != -1 && selected_piece.col != -1 && selected_square.row != -1 && selected_square.col != -1){
                selected_piece.row = -1;
                selected_piece.col = -1;

                selected_square.row = -1;
                selected_square.col = -1;

                piece_selected = 0;
                square_selected = 0;
            }

            else if (selected_piece.row != -1 && selected_piece.col != -1 && selected_square.row == -1 && selected_square.col == -1){
                piece_selected = 1;
                square_selected = 0;
            }

        }

        SDL_Delay(500);



    }

    EXIT(&game, &base, &white, &black);

    return 0;
}
