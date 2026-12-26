#include "Board.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <utility>
#include <algorithm>

// Create the constructor for the Board
Board::Board()
{
	m_whiteToMove = true; // White always makes the first move
	m_enPassantTarget = {-1, -1};
	m_canWhiteKingSide = true;
	m_canWhiteQueenSide = true;
	m_canBlackKingSide = true;
	m_canBlackQueenSide = true;

	// Set the starting board position
	m_board[0][0] = B_ROOK;
	m_board[0][1] = B_KNIGHT;
	m_board[0][2] = B_BISHOP;
	m_board[0][3] = B_QUEEN;
	m_board[0][4] = B_KING;
	m_board[0][5] = B_BISHOP;
	m_board[0][6] = B_KNIGHT;
	m_board[0][7] = B_ROOK;

	// Place the black and white pawns using a for loop
	for (int i = 0; i < 8; i++)
	{
		m_board[1][i] = B_PAWN; // Black Pawns
		m_board[6][i] = W_PAWN; // White Pawns
	}

	// White pieces
	m_board[7][0] = W_ROOK;
	m_board[7][1] = W_KNIGHT;
	m_board[7][2] = W_BISHOP;
	m_board[7][3] = W_QUEEN;
	m_board[7][4] = W_KING;
	m_board[7][5] = W_BISHOP;
	m_board[7][6] = W_KNIGHT;
	m_board[7][7] = W_ROOK;

	// Initialize all empty squares in the middle
	// Should be all the columns of the rows starting from the third row (black region) to the 7 rows
	for (int row = 2; row < 6; row++)
	{
		for (int col = 0; col < 8; col++)
		{
			m_board[row][col] = EMPTY;
		}
	}

	GameState initial_state;
	saveState(initial_state);
	m_history.push_back(initial_state);
}

// Is it white's turn
bool Board::isWhiteToMove()
{
	return m_whiteToMove;
}

// print function
void Board::print()
{
	std::cout << "\n a b c d e f g h\n";
	std::cout << "-------------------\n";

	for (int row = 0; row < 8; ++row)
	{
		std::cout << 8 - row << "|"; // print row number
		for (int col = 0; col < 8; ++col)
		{
			std::cout << getPieceChar(m_board[row][col]) << "|";
		}
		std::cout << " " << 8 - row << "\n"; // print row number again
	}
	std::cout << "-------------------\n";
	std::cout << " a b c d e f g h\n\n";
}

// Helper function to map piece integers to display characters
char Board::getPieceChar(int piece)
{
	switch (piece)
	{
	case EMPTY:
		return ' ';
	case W_PAWN:
		return 'P';
	case W_KNIGHT:
		return 'N';
	case W_BISHOP:
		return 'B';
	case W_ROOK:
		return 'R';
	case W_QUEEN:
		return 'Q';
	case W_KING:
		return 'K';
	case B_PAWN:
		return 'p';
	case B_KNIGHT:
		return 'n';
	case B_BISHOP:
		return 'b';
	case B_ROOK:
		return 'r';
	case B_QUEEN:
		return 'q';
	case B_KING:
		return 'k';
	default:
		return '?'; // Should not happen
	}
}

void Board::makeMove(const Move &move)
{
	//  Save the current state to history
	GameState current_state;
	saveState(current_state);
	m_history.push_back(current_state);

	//  Clear the redo stack
	m_redoStack.clear();

	int pieceToMove = m_board[move.from_row][move.from_col];
	int capturedPiece = m_board[move.to_row][move.to_col]; // Piece on target square

	// Disable Castling Rights when a king or rook moves
	if (pieceToMove == W_KING)
	{
		m_canWhiteKingSide = false;
		m_canWhiteQueenSide = false;
	}
	else if (pieceToMove == B_KING)
	{
		m_canBlackKingSide = false;
		m_canBlackQueenSide = false;
	}

	if (move.from_row == 7 && move.from_col == 0)
	{
		m_canWhiteQueenSide = false; // a1 Rook moved
	}
	else if (move.from_row == 7 && move.from_col == 7)
	{
		m_canWhiteKingSide = false; // h1 Rook moved
	}
	else if (move.from_row == 0 && move.from_col == 0)
	{
		m_canBlackQueenSide = false; // a8 Rook moved
	}
	else if (move.from_row == 0 && move.from_col == 7)
	{
		m_canBlackKingSide = false; // h8 Rook moved
	}

	// Also disable castling if a rook is captured on its starting square
	if (move.to_row == 7 && move.to_col == 0)
	{
		m_canWhiteQueenSide = false;
	}
	else if (move.to_row == 7 && move.to_col == 7)
	{
		m_canWhiteKingSide = false;
	}
	else if (move.to_row == 0 && move.to_col == 0)
	{
		m_canBlackQueenSide = false;
	}
	else if (move.to_row == 0 && move.to_col == 7)
	{
		m_canBlackKingSide = false;
	}

	if (capturedPiece != EMPTY)
	{
		if (m_whiteToMove)
			m_blackCaptured.push_back(capturedPiece);
		else
			m_whiteCaptured.push_back(capturedPiece);
	}

	//  Check for En Passant capture
	if (std::abs(pieceToMove) == W_PAWN &&
		move.to_row == m_enPassantTarget.first &&
		move.to_col == m_enPassantTarget.second)
	{
		if (m_whiteToMove)
		{
			m_board[move.to_row + 1][move.to_col] = EMPTY;
			m_blackCaptured.push_back(B_PAWN); // Add the captured pawn
		}
		else
		{
			m_board[move.to_row - 1][move.to_col] = EMPTY;
			m_whiteCaptured.push_back(W_PAWN); // Add the captured pawn
		}
	}

	// Make the move
	m_board[move.to_row][move.to_col] = pieceToMove;
	m_board[move.from_row][move.from_col] = EMPTY;

	// Handle Rook's move if castle
	if (std::abs(pieceToMove) == W_KING && std::abs(move.from_col - move.to_col) == 2)
	{
		if (move.to_col == 6)
		{ // Kingside
			m_board[move.from_row][5] = m_board[move.from_row][7];
			m_board[move.from_row][7] = EMPTY;
		}
		else if (move.to_col == 2)
		{ // Queenside
			m_board[move.from_row][3] = m_board[move.from_row][0];
			m_board[move.from_row][0] = EMPTY;
		}
	}

	// Handle promotion
	if (move.promotion_piece != EMPTY)
	{
		m_board[move.to_row][move.to_col] = move.promotion_piece;
	}

	// Set new En Passant target
	m_enPassantTarget = {-1, -1};
	if (std::abs(pieceToMove) == W_PAWN && std::abs(move.from_row - move.to_row) == 2)
	{
		if (m_whiteToMove)
			m_enPassantTarget = {move.to_row + 1, move.to_col};
		else
			m_enPassantTarget = {move.to_row - 1, move.to_col};
	}

	// 10. Sort captured lists
	std::sort(m_whiteCaptured.begin(), m_whiteCaptured.end());
	std::sort(m_blackCaptured.begin(), m_blackCaptured.end());

	// Flip the turn
	m_whiteToMove = !m_whiteToMove;
}

std::vector<Move> Board::getPawnMoves(int row, int col)
{
	std::vector<Move> moves;
	int piece = m_board[row][col];

	if (piece == W_PAWN)
	{
		int one_step_row = row - 1;
		bool is_promotion = (one_step_row == 0);

		// One Step Forward ---
		if (one_step_row >= 0 && m_board[one_step_row][col] == EMPTY)
		{
			if (is_promotion)
			{
				moves.push_back(Move{row, col, one_step_row, col, W_QUEEN});
				moves.push_back(Move{row, col, one_step_row, col, W_ROOK});
				moves.push_back(Move{row, col, one_step_row, col, W_BISHOP});
				moves.push_back(Move{row, col, one_step_row, col, W_KNIGHT});
			}
			else
			{
				moves.push_back(Move{row, col, one_step_row, col});
			}
		}

		// Two Steps Forward
		if (row == 6)
		{
			int two_steps_row = row - 2;
			if (m_board[one_step_row][col] == EMPTY && m_board[two_steps_row][col] == EMPTY)
			{
				moves.push_back(Move{row, col, two_steps_row, col});
			}
		}

		// Captures
		int d_col[] = {-1, 1}; // {-1: left, 1: right}
		for (int dc : d_col)
		{
			int capture_col = col + dc;
			if (one_step_row >= 0 && capture_col >= 0 && capture_col < 8)
			{
				// Normal Capture
				if (m_board[one_step_row][capture_col] < 0)
				{
					if (is_promotion)
					{
						moves.push_back(Move{row, col, one_step_row, capture_col, W_QUEEN});
						moves.push_back(Move{row, col, one_step_row, capture_col, W_ROOK});
						moves.push_back(Move{row, col, one_step_row, capture_col, W_BISHOP});
						moves.push_back(Move{row, col, one_step_row, capture_col, W_KNIGHT});
					}
					else
					{
						moves.push_back(Move{row, col, one_step_row, capture_col});
					}
				}
				// En Passant Capture
				else if (one_step_row == m_enPassantTarget.first && capture_col == m_enPassantTarget.second)
				{
					moves.push_back(Move{row, col, one_step_row, capture_col});
				}
			}
		}
	}
	else if (piece == B_PAWN)
	{
		int one_step_row = row + 1;
		bool is_promotion = (one_step_row == 7);

		// One Step Forward
		if (one_step_row < 8 && m_board[one_step_row][col] == EMPTY)
		{
			if (is_promotion)
			{
				moves.push_back(Move{row, col, one_step_row, col, B_QUEEN});
				moves.push_back(Move{row, col, one_step_row, col, B_ROOK});
				moves.push_back(Move{row, col, one_step_row, col, B_BISHOP});
				moves.push_back(Move{row, col, one_step_row, col, B_KNIGHT});
			}
			else
			{
				moves.push_back(Move{row, col, one_step_row, col});
			}
		}

		// Two Steps Forward
		if (row == 1)
		{
			int two_steps_row = row + 2;
			if (m_board[one_step_row][col] == EMPTY && m_board[two_steps_row][col] == EMPTY)
			{
				moves.push_back(Move{row, col, two_steps_row, col});
			}
		}

		// Captures
		int d_col[] = {-1, 1}; // {-1: left, 1: right}
		for (int dc : d_col)
		{
			int capture_col = col + dc;
			if (one_step_row < 8 && capture_col >= 0 && capture_col < 8)
			{
				// Normal Capture
				if (m_board[one_step_row][capture_col] > 0)
				{
					if (is_promotion)
					{
						moves.push_back(Move{row, col, one_step_row, capture_col, B_QUEEN});
						moves.push_back(Move{row, col, one_step_row, capture_col, B_ROOK});
						moves.push_back(Move{row, col, one_step_row, capture_col, B_BISHOP});
						moves.push_back(Move{row, col, one_step_row, capture_col, B_KNIGHT});
					}
					else
					{
						moves.push_back(Move{row, col, one_step_row, capture_col});
					}
				}
				// En Passant Capture
				else if (one_step_row == m_enPassantTarget.first && capture_col == m_enPassantTarget.second)
				{
					moves.push_back(Move{row, col, one_step_row, capture_col});
				}
			}
		}
	}
	return moves;
}

std::vector<Move> Board::getKnightMoves(int row, int col)
{
	std::vector<Move> moves;

	// Get the color of the knight
	// We can check if the piece > 0 (White) or < 0 (Black)
	bool isWhite = (m_board[row][col] > 0);

	// This array holds all 8 possible "L" shape moves
	// (change in row, change in col)
	int d_row[] = {-2, -2, -1, -1, 1, 1, 2, 2};
	int d_col[] = {-1, 1, -2, 2, -2, 2, -1, 1};

	for (int i = 0; i < 8; ++i)
	{
		int new_row = row + d_row[i];
		int new_col = col + d_col[i];

		// Check if the new position is on the board
		if (new_row >= 0 && new_row < 8 && new_col >= 0 && new_col < 8)
		{
			// check the piece at the landing square
			int landing_piece = m_board[new_row][new_col];

			// Is the square empty?
			if (landing_piece == EMPTY)
			{
				moves.push_back(Move{row, col, new_row, new_col});
			}

			// No? Is it an enemy piece?
			else if (landing_piece > 0 && !isWhite)
			{
				moves.push_back(Move{row, col, new_row, new_col});
			}

			else if (landing_piece < 0 && isWhite)
			{
				moves.push_back(Move{row, col, new_row, new_col});
			}
			// If it's a friendly piece, do nothing
		}
	}
	return moves;
}

std::vector<Move> Board::getRookMoves(int row, int col)
{
	std::vector<Move> moves;
	bool isWhite = (m_board[row][col] > 0);

	// Check moves up. Decreasing row
	for (int new_row = row - 1; new_row >= 0; --new_row)
	{
		int landing_piece = m_board[new_row][col];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, new_row, col});
		}
		else if ((landing_piece < 0 && isWhite) || (!isWhite && landing_piece > 0))
		{
			// enemy piece
			moves.push_back(Move{row, col, new_row, col}); // Add capture then stop
			break;
		}
		else
		{
			// It's a friendly piece
			break;
		}
	}

	// check moves down: Increasing row
	for (int new_row = row + 1; new_row < 8; ++new_row)
	{
		int landing_piece = m_board[new_row][col];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, new_row, col});
		}
		else if ((landing_piece < 0 && isWhite) || (!isWhite && landing_piece > 0))
		{
			// enemy piece
			moves.push_back(Move{row, col, new_row, col}); // Add capture then stop
			break;
		}
		else
		{
			// It's a friendly piece
			break;
		}
	}

	// Check moves LEFT. Decreasing col
	for (int new_col = col - 1; new_col >= 0; --new_col)
	{
		int landing_piece = m_board[row][new_col];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, row, new_col});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, row, new_col});
			break;
		}
		else
		{
			break;
		}
	}

	// Check moves RIGHT. Increasing col
	for (int new_col = col + 1; new_col < 8; ++new_col)
	{
		int landing_piece = m_board[row][new_col];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, row, new_col});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, row, new_col});
			break;
		}
		else
		{
			break;
		}
	}
	return moves;
}

std::vector<Move> Board::getBishopMoves(int row, int col)
{
	std::vector<Move> moves;
	bool isWhite = (m_board[row][col] > 0);

	// Check UP-RIGHT (row--, col++)
	for (int r = row - 1, c = col + 1; r >= 0 && c < 8; --r, ++c)
	{
		int landing_piece = m_board[r][c];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, r, c});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, r, c});
			break;
		}
		else
		{
			break;
		}
	}

	// Check Up left (row--, col--)
	for (int r = row - 1, c = col - 1; r >= 0 && c >= 0; --r, --c)
	{
		int landing_piece = m_board[r][c];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, r, c});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, r, c});
			break;
		}
		else
		{
			break;
		}
	}

	// Check DOWN-RIGHT (row++, col++)
	for (int r = row + 1, c = col + 1; r < 8 && c < 8; ++r, ++c)
	{
		int landing_piece = m_board[r][c];

		if (landing_piece == EMPTY)
		{
			moves.push_back({row, col, r, c});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, r, c});
			break;
		}
		else
		{
			break;
		}
	}
	// Check DOWN-LEFT (row++, col--)
	for (int r = row + 1, c = col - 1; r < 8 && c >= 0; ++r, --c)
	{
		int landing_piece = m_board[r][c];

		if (landing_piece == EMPTY)
		{
			moves.push_back(Move{row, col, r, c});
		}
		else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
		{
			moves.push_back(Move{row, col, r, c});
			break;
		}
		else
		{
			break;
		}
	}

	return moves;
}

std::vector<Move> Board::getQueenMoves(int row, int col)
{
	std::vector<Move> moves = getRookMoves(row, col);
	;
	std::vector<Move> bishopMoves = getBishopMoves(row, col);
	;

	moves.insert(moves.end(), bishopMoves.begin(), bishopMoves.end());

	return moves;
}

std::vector<Move> Board::getKingMoves(int row, int col)
{
	std::vector<Move> moves;
	bool isWhite = (m_board[row][col] > 0);

	// Generate Castling Moves
	if (!isKingInCheck(isWhite))
	{ // Not in check
		if (isWhite)
		{
			// Check White Kingside (0-0)
			if (m_canWhiteKingSide && m_board[7][5] == EMPTY && m_board[7][6] == EMPTY &&
				!isSquareAttacked(7, 5, false) && !isSquareAttacked(7, 6, false))
			{
				moves.push_back(Move{7, 4, 7, 6}); // e1 to g1
			}
			// Check White Queen side (0-0-0)
			if (m_canWhiteQueenSide && m_board[7][1] == EMPTY && m_board[7][2] == EMPTY && m_board[7][3] == EMPTY &&
				!isSquareAttacked(7, 2, false) && !isSquareAttacked(7, 3, false))
			{
				moves.push_back(Move{7, 4, 7, 2}); // e1 to c1
			}
		}
		else
		{
			// Check Black Kingside (0-0)
			if (m_canBlackKingSide && m_board[0][5] == EMPTY && m_board[0][6] == EMPTY &&
				!isSquareAttacked(0, 5, true) && !isSquareAttacked(0, 6, true))
			{
				moves.push_back(Move{0, 4, 0, 6}); // e8 to g8
			}
			// Check Black Queen side (0-0-0)
			if (m_canBlackQueenSide && m_board[0][1] == EMPTY && m_board[0][2] == EMPTY && m_board[0][3] == EMPTY &&
				!isSquareAttacked(0, 2, true) && !isSquareAttacked(0, 3, true))
			{
				moves.push_back(Move{0, 4, 0, 2}); // e8 to c8
			}
		}
	}

	int d_row[] = {-1, -1, -1, 0, 0, 1, 1, 1};
	int d_col[] = {-1, 0, 1, -1, 1, -1, 0, 1};

	for (int i = 0; i < 8; ++i)
	{
		int new_row = row + d_row[i];
		int new_col = col + d_col[i];

		// Check if the new position is on the board
		if (new_row >= 0 && new_row < 8 && new_col >= 0 && new_col < 8)
		{
			int landing_piece = m_board[new_row][new_col];

			if (landing_piece == EMPTY)
			{
				moves.push_back(Move{row, col, new_row, new_col});
			}
			else if ((isWhite && landing_piece < 0) || (!isWhite && landing_piece > 0))
			{
				moves.push_back(Move{row, col, new_row, new_col});
			}
		}
	}
	return moves;
}

std::vector<Move> Board::getLegalMoves()
{
	std::vector<Move> legalMoves;		// This will hold all the legal moves we find after check-testing
	std::vector<Move> pseudoLegalMoves; // All moves before check-testing

	// Loop over every square on the board
	for (int row = 0; row < 8; ++row)
	{
		for (int col = 0; col < 8; ++col)
		{
			int piece = m_board[row][col];
			if (piece == EMPTY)
			{
				continue; // skip empty squares
			}
			// check if the piece belongs to the current player
			// White's turn AND piece is white or vice versa
			if ((m_whiteToMove && piece > 0) || (!m_whiteToMove && piece < 0))
			{
				// Use switch to decide which "specialist" function to call
				// We use std::abs(piece) to treat W_PAWN and B_PAWN the same
				switch (std::abs(piece))
				{
				case W_PAWN:
				{ // Need brackets for variable declaration in a switch
					std::vector<Move> pawnMoves = getPawnMoves(row, col);
					// Add all found moves to our master list
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), pawnMoves.begin(), pawnMoves.end());
				}
				break;

				case W_KNIGHT:
				{
					std::vector<Move> knightMoves = getKnightMoves(row, col);
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), knightMoves.begin(), knightMoves.end());
				}
				break;
				case W_BISHOP:
				{
					std::vector<Move> bishopMoves = getBishopMoves(row, col);
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), bishopMoves.begin(), bishopMoves.end());
				}
				break;
				case W_ROOK:
				{
					std::vector<Move> rookMoves = getRookMoves(row, col);
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), rookMoves.begin(), rookMoves.end());
				}
				break;
				case W_QUEEN:
				{
					std::vector<Move> queenMoves = getQueenMoves(row, col);
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), queenMoves.begin(), queenMoves.end());
				}
				break;
				case W_KING:
				{
					std::vector<Move> kingMoves = getKingMoves(row, col);
					pseudoLegalMoves.insert(pseudoLegalMoves.end(), kingMoves.begin(), kingMoves.end());
				}
				break;
				}
			}
		}
	}

	// Filter for truly legal moves without copying Board/history vectors
	for (const Move &move : pseudoLegalMoves)
	{
		int pieceToMove = m_board[move.from_row][move.from_col];
		int capturedPiece = m_board[move.to_row][move.to_col];

		// Track en passant capture if applicable
		bool isEnPassant = (std::abs(pieceToMove) == W_PAWN &&
			move.to_row == m_enPassantTarget.first &&
			move.to_col == m_enPassantTarget.second);
		int epRow = m_whiteToMove ? (move.to_row + 1) : (move.to_row - 1);
		int epCaptured = isEnPassant ? m_board[epRow][move.to_col] : EMPTY;

		// Apply move directly to m_board
		m_board[move.to_row][move.to_col] = (move.promotion_piece != EMPTY)
			? move.promotion_piece
			: pieceToMove;
		m_board[move.from_row][move.from_col] = EMPTY;
		if (isEnPassant)
		{
			m_board[epRow][move.to_col] = EMPTY;
		}

		// Test legality for the side making the move
		if (!isKingInCheck(m_whiteToMove))
		{
			legalMoves.push_back(move);
		}

		// Restore m_board
		m_board[move.from_row][move.from_col] = pieceToMove;
		m_board[move.to_row][move.to_col] = capturedPiece;
		if (isEnPassant)
		{
			m_board[epRow][move.to_col] = epCaptured;
		}
	}
	return legalMoves;
}

bool Board::isSquareAttacked(int row, int col, bool byWhite)
{
	// Check for Pawn attacks
	// We check the squares where an attacking pawn would have to be
	if (byWhite)
	{
		if (row + 1 < 8)
		{
			// Look for a white Pawn at (row + 1, col - 1) or (row + 1, col+1)
			if ((col - 1 >= 0 && m_board[row + 1][col - 1] == W_PAWN) || (col + 1 < 8 && m_board[row + 1][col + 1] == W_PAWN))
			{
				return true;
			}
		}
	}
	else
	{ // Check for Black Pawn
		if (row - 1 >= 0)
		{
			if ((col - 1 >= 0 && m_board[row - 1][col - 1] == B_PAWN) || (col + 1 < 8 && m_board[row - 1][col + 1] == B_PAWN))
			{
				return true;
			}
		}
	}

	// Check for Knigh Attacks
	int d_row[] = {-2, -2, -1, -1, 1, 1, 2, 2};
	int d_col[] = {-1, 1, -2, 2, -2, 2, -1, 1};
	int knight_to_find = byWhite ? W_KNIGHT : B_KNIGHT;

	for (int i = 0; i < 8; ++i)
	{
		int r = row + d_row[i];
		int c = col + d_col[i];
		if (r >= 0 && r < 8 && c >= 0 && c < 8 && m_board[r][c] == knight_to_find)
		{
			return true;
		}
	}

	// Check for Sliding attacks (Rook, Bishop, Queen)
	// Check all 8 directions (4 straight, 4 diagonal)

	// Pieces to find
	int rook_to_find = byWhite ? W_ROOK : B_ROOK;
	int bishop_to_find = byWhite ? W_BISHOP : B_BISHOP;
	int queen_to_find = byWhite ? W_QUEEN : B_QUEEN;

	// Straight directions (for Rooks and Queens)
	int straight_dr[] = {-1, 1, 0, 0};
	int straight_dc[] = {0, 0, -1, 1};
	for (int i = 0; i < 4; ++i)
	{
		for (int step = 1;; ++step)
		{
			int r = row + straight_dr[i] * step;
			int c = col + straight_dc[i] * step;
			if (r < 0 || r >= 8 || c < 0 || c >= 8)
				break; // off board

			int piece = m_board[r][c];
			if (piece != EMPTY)
			{
				if (piece == rook_to_find || piece == queen_to_find)
					return true;
				break; // Blocked by another piece
			}
		}
	}

	// Diagonal directions
	int diag_dr[] = {-1, -1, 1, 1};
	int diag_dc[] = {-1, 1, -1, 1};
	for (int i = 0; i < 4; ++i)
	{
		for (int step = 1;; ++step)
		{
			int r = row + diag_dr[i] * step;
			int c = col + diag_dc[i] * step;
			if (r < 0 || r >= 8 || c < 0 || c >= 8)
				break; // Off board

			int piece = m_board[r][c];
			if (piece != EMPTY)
			{
				if (piece == bishop_to_find || piece == queen_to_find)
					return true;
				break; // Blocked by another piece
			}
		}
	}

	// Check for King attacks
	int king_to_find = byWhite ? W_KING : B_KING;
	for (int dr = -1; dr <= 1; ++dr)
	{
		for (int dc = -1; dc <= 1; ++dc)
		{
			if (dr == 0 && dc == 0)
				continue;
			int r = row + dr;
			int c = col + dc;
			if (r >= 0 && r < 8 && c >= 0 && c < 8 && m_board[r][c] == king_to_find)
			{
				return true;
			}
		}
	}

	// If we've checked everything and found nothing
	return false;
}

std::pair<int, int> Board::findKing(bool whiteKing)
{
	int king_to_find = whiteKing ? W_KING : B_KING;

	for (int row = 0; row < 8; ++row)
	{
		for (int col = 0; col < 8; ++col)
		{
			if (m_board[row][col] == king_to_find)
			{
				return {row, col};
			}
		}
	}
	// This should never happen in a real game, but it's good to have
	return {-1, -1};
}

bool Board::isKingInCheck(bool whiteKing)
{
	// Find the king
	std::pair<int, int> king_pos = findKing(whiteKing);

	// Check if that square is attacked by the OPPONENT
	// if we're checking the white King, we check for attacks by Black (!whiteKing)
	return isSquareAttacked(king_pos.first, king_pos.second, !whiteKing);
}

std::vector<std::vector<int>> Board::getBoardState()
{
	// Create an 8x8 vector
	std::vector<std::vector<int>> board_state(8, std::vector<int>(8));

	for (int row = 0; row < 8; ++row)
	{
		for (int col = 0; col < 8; ++col)
		{
			board_state[row][col] = m_board[row][col];
		}
	}
	return board_state;
}

bool Board::checkInsufficientMaterial()
{
	// This is a helper to check for draws like K vs K, K+N vs K, etc
	int white_knights = 0;
	int black_knights = 0;
	int white_bishops = 0;
	int black_bishops = 0;
	int other_pieces = 0; // Pawns, Rooks, Queens

	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			int piece = m_board[r][c];
			switch (piece)
			{
			case W_KNIGHT:
				white_knights++;
				break;
			case B_KNIGHT:
				black_knights++;
				break;
			case W_BISHOP:
				white_bishops++;
				break;
			case B_BISHOP:
				black_bishops++;
				break;
			case W_PAWN:
			case B_PAWN:
			case W_ROOK:
			case B_ROOK:
			case W_QUEEN:
			case B_QUEEN:
				other_pieces++;
				break;
			}
		}
	}

	// If there are any pawns, rooks, or queens, it's not a draw
	if (other_pieces > 0)
	{
		return false;
	}

	// K vs K
	if (white_knights + white_bishops + black_knights + black_bishops == 0)
	{
		return true;
	}

	// K+N vs K
	if (white_knights == 1 && (black_knights + black_bishops == 0))
	{
		return true;
	}
	if (black_knights == 1 && (white_knights + white_bishops == 0))
	{
		return true;
	}

	// K+B vs K
	if (white_bishops == 1 && (black_knights + black_bishops == 0))
	{
		return true;
	}
	if (black_bishops == 1 && (white_knights + white_bishops == 0))
	{
		return true;
	}

	// K+B vs K+B (both bishops on same color)
	if (white_bishops == 1 && black_bishops == 1 && white_knights == 0 && black_knights == 0)
	{
		// Determine the color of the bishops
		std::pair<int, int> white_bishop_pos = {-1, -1};
		std::pair<int, int> black_bishop_pos = {-1, -1};
		for (int r = 0; r < 8; ++r)
		{
			for (int c = 0; c < 8; ++c)
			{
				if (m_board[r][c] == W_BISHOP)
				{
					white_bishop_pos = {r, c};
				}
				else if (m_board[r][c] == B_BISHOP)
				{
					black_bishop_pos = {r, c};
				}
			}
		}
		if (white_bishop_pos.first != -1 && black_bishop_pos.first != -1)
		{
			bool white_bishop_color = (white_bishop_pos.first + white_bishop_pos.second) % 2;
			bool black_bishop_color = (black_bishop_pos.first + black_bishop_pos.second) % 2;
			if (white_bishop_color == black_bishop_color)
			{
				return true;
			}
		}
	}
	return false;
}

GameStatus Board::getGameStatus()
{
	// First check for insufficient material
	if (checkInsufficientMaterial())
	{
		return GameStatus::DRAW_INSUFFICIENT_MATERIAL;
	}

	// Get all legal moves
	std::vector<Move> legalMoves = getLegalMoves();

	if (legalMoves.empty())
	{
		// No legal moves available
		if (isKingInCheck(m_whiteToMove))
		{
			return m_whiteToMove ? GameStatus::BLACK_WINS_CHECKMATE : GameStatus::WHITE_WINS_CHECKMATE;
		}
		else
		{
			return GameStatus::DRAW_STALEMATE;
		}
	}
	return GameStatus::IN_PROGRESS;
}

void Board::saveState(GameState &state)
{
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			state.board[r][c] = m_board[r][c];
		}
	}

	state.whiteToMove = m_whiteToMove;
	state.enPassantTarget = m_enPassantTarget;
	state.canWhiteKingSide = m_canWhiteKingSide;
	state.canWhiteQueenSide = m_canWhiteQueenSide;
	state.canBlackKingSide = m_canBlackKingSide;
	state.canBlackQueenSide = m_canBlackQueenSide;
	state.whiteCaptured = m_whiteCaptured;
	state.blackCaptured = m_blackCaptured;
}

void Board::restoreState(const GameState &state)
{
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			m_board[r][c] = state.board[r][c];
		}
	}

	m_whiteToMove = state.whiteToMove;
	m_enPassantTarget = state.enPassantTarget;
	m_canWhiteKingSide = state.canWhiteKingSide;
	m_canWhiteQueenSide = state.canWhiteQueenSide;
	m_canBlackKingSide = state.canBlackKingSide;
	m_canBlackQueenSide = state.canBlackQueenSide;
	m_whiteCaptured = state.whiteCaptured;
	m_blackCaptured = state.blackCaptured;
}

bool Board::undoMove()
{
	if (m_history.size() <= 1)
	{				  // 1 because we keep the initial state
		return false; // Nothing to undo
	}

	// Save the current state to the redo stack
	GameState current_state;
	saveState(current_state);
	m_redoStack.push_back(current_state);

	// Load the previous state from history
	GameState last_state = m_history.back();
	m_history.pop_back();
	restoreState(last_state);

	return true;
}

bool Board::redoMove()
{
	if (m_redoStack.empty())
	{
		return false; // Nothing to redo
	}

	// Save the current state back to the history
	GameState current_state;
	saveState(current_state);
	m_history.push_back(current_state);

	// Load the next state from the redo stack
	GameState next_state = m_redoStack.back();
	m_redoStack.pop_back();
	restoreState(next_state);

	return true;
}

std::vector<int> Board::getWhiteCaptured() { return m_whiteCaptured; }
std::vector<int> Board::getBlackCaptured() { return m_blackCaptured; }

std::vector<std::vector<std::vector<int>>> Board::getFeaturePlanes() {
	// Initialize our 18x8x8 tensor, with all values set to 0
	std::vector<std::vector<std::vector<int>>> planes(18, std::vector<std::vector<int>>(8, std::vector<int>(8, 0)));

	// Planes 0-11: Piece Positions
	for (int r = 0; r < 8; ++r) {
		for (int c = 0; c < 8; ++c) {
			int piece = m_board[r][c];
			int plane_idx = -1;

			switch (piece) {
				case W_PAWN:   plane_idx = 0; break;
				case W_KNIGHT: plane_idx = 1; break;
                case W_BISHOP: plane_idx = 2; break;
                case W_ROOK:   plane_idx = 3; break;
                case W_QUEEN:  plane_idx = 4; break;
                case W_KING:   plane_idx = 5; break;
                case B_PAWN:   plane_idx = 6; break;
                case B_KNIGHT: plane_idx = 7; break;
                case B_BISHOP: plane_idx = 8; break;
                case B_ROOK:   plane_idx = 9; break;
                case B_QUEEN:  plane_idx = 10; break;
                case B_KING:   plane_idx = 11; break;

				}

			if (plane_idx != -1) {
				planes[plane_idx][r][c] = 1;
			}
		}
	}

	// Planes 12 - 15: Castling Rights
	if (m_canWhiteKingSide) std::fill(planes[12].begin(), planes[12].end(), std::vector<int>(8, 1));
	if (m_canWhiteQueenSide) std::fill(planes[13].begin(), planes[13].end(), std::vector<int>(8, 1));
	if (m_canBlackKingSide) std::fill(planes[14].begin(), planes[14].end(), std::vector<int>(8, 1));
	if (m_canBlackQueenSide) std::fill(planes[15].begin(), planes[15].end(), std::vector<int>(8, 1));

	// Plane 16: En passant target (single capture)
	if (m_enPassantTarget.first != -1) {
		planes[16][m_enPassantTarget.first][m_enPassantTarget.second] = 1;
	}

	// Plane 17: Player's Turn (full plane). Zeros for Black
	if (m_whiteToMove) {
		std::fill(planes[17].begin(), planes[17].end(), std::vector<int>(8, 1));
	}

	return planes;
}
