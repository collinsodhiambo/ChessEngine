import time
import random
import chess

def benchmark_rollouts(num_games=200, max_plies=200):
	total_moves = 0
	t0 = time.perf_counter()

	for _ in range(num_games):
		board = chess.Board()
		for _ in range(max_plies):
			moves = board.getLegalMoves()
			if not moves:
				break
			board.makeMove(random.choice(moves))
			total_moves += 1

	elapsed = time.perf_counter() - t0
	print(f"Games: {num_games} | Moves: {total_moves} | Time: {elapsed:.3f}s")
	print(f"Rollouts/sec: {num_games / elapsed:.1f}")
	print(f"Moves/sec:    {total_moves / elapsed:.1f}")


if __name__ == "__main__":
	benchmark_rollouts()
