# CG2 DirectX Engine

`main` からゲーム固有のシーン、Player、編集用アセットを除き、エンジンをビルドして起動するための最小構成にしたブランチです。

## 必要環境

- Visual Studio 2026
- Desktop development with C++
- MSVC v145 toolset
- Windows 10/11 SDK

## ビルド

`project/CG2_DirectX.sln` をVisual Studioで開き、`x64` の `Debug`、`Development`、または `Release` をビルドします。

コマンドラインではDeveloper PowerShellから次のように実行できます。

```powershell
msbuild project\CG2_DirectX.sln /m /p:Configuration=Debug /p:Platform=x64
```

生成物は `generated/Outputs/<Configuration>/` に出力されます。シェーダーを相対パスで読み込むため、実行時の作業ディレクトリは `project/` にしてください。Visual Studioからの実行時は自動的に設定されます。

## 含まれるもの

- DirectX 12の初期化、入力、音声、描画、リソース管理
- 2D、3D、パーティクル、ポストエフェクト、当たり判定、数学処理
- 実行時コンパイル用HLSLシェーダーと既定テクスチャ
- Assimp、DirectXTex、Dear ImGui、nlohmann/json
- 空の画面を起動する最小アプリケーション

ゲーム固有のシーンやアセットは、このブランチを元に別途追加してください。
