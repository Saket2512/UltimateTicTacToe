using System;
using System.Runtime.InteropServices;
using UnityEngine;

public class GameBridge : MonoBehaviour
{
#if UNITY_ANDROID && !UNITY_EDITOR
    private const string DllName = "UltimateTTTLogic";

    [DllImport(DllName)]
    private static extern IntPtr createGame();

    [DllImport(DllName)]
    private static extern bool makeMove(IntPtr handle, int boardIdx, int cellIdx);

    [DllImport(DllName)]
    private static extern bool isValidMove(IntPtr handle, int boardIdx, int cellIdx);
#endif

    private IntPtr gameHandle = IntPtr.Zero;

    void Awake()
    {
#if UNITY_ANDROID && !UNITY_EDITOR
        gameHandle = createGame();
        Debug.Log("✅ Native game created");
#else
        Debug.LogWarning("⚠ Native logic disabled in Unity Editor");
#endif
    }

    public bool ValidateMove(int boardIdx, int cellIdx)
    {
#if UNITY_ANDROID && !UNITY_EDITOR
        if (gameHandle == IntPtr.Zero) return false;
        return isValidMove(gameHandle, boardIdx, cellIdx);
#else
        // Editor mock (temporary)
        return true;
#endif
    }

    public bool ExecuteMove(int boardIdx, int cellIdx)
    {
#if UNITY_ANDROID && !UNITY_EDITOR
        if (gameHandle == IntPtr.Zero) return false;
        return makeMove(gameHandle, boardIdx, cellIdx);
#else
        return true;
#endif
    }
}
