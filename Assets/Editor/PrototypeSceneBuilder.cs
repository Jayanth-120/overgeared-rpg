#if UNITY_EDITOR
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;
using UnityEngine.SceneManagement;
using OvergearedPrototype;

public static class PrototypeSceneBuilder
{
    [MenuItem("Overgeared Prototype/Create Playable Demo Scene")]
    public static void CreateDemo()
    {
        var scene = EditorSceneManager.NewScene(NewSceneSetup.EmptyScene, NewSceneMode.Single);
        new GameObject("Prototype World").AddComponent<PrototypeWorld>();
        string path = "Assets/Scenes/PlayableDemo.unity";
        EditorSceneManager.SaveScene(scene, path);
        EditorBuildSettings.scenes = new[] { new EditorBuildSettingsScene(path, true) };
        Debug.Log("Created PlayableDemo. Press Play. Controls: WASD, Space/click, E save, R return, H enhance.");
    }

    [MenuItem("Overgeared Prototype/Create and Play Demo")]
    public static void CreateAndPlay()
    {
        CreateDemo();
        EditorApplication.isPlaying = true;
    }
}
#endif
