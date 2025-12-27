using UnityEngine;

public class GameTest : MonoBehaviour
{
    private GameBridge game;

    void Start()
    {
        game = FindObjectOfType<GameBridge>();

        if (game == null)
        {
            Debug.LogError("❌ GameBridge not found!");
            return;
        }

        Debug.Log("🟢 Testing native C++ logic...");

        TestMove(0, 0); // board 0, cell 0
        TestMove(0, 0); // invalid (same cell)
        TestMove(0, 1); // next valid move
    }

    void TestMove(int board, int cell)
    {
        bool valid = game.ValidateMove(board, cell);
        Debug.Log($"ValidateMove({board},{cell}) = {valid}");

        if (valid)
        {
            bool executed = game.ExecuteMove(board, cell);
            Debug.Log($"ExecuteMove({board},{cell}) = {executed}");
        }
    }
}
