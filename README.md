# pasori - 研究室入退室管理システム

PaSoRi（Sony RC-S300等）を使って学生証（FeliCa）を読み取り，研究室メンバーの入退室を管理するシステムです．
C++ と Python を pybind11 で連携し，NFCカード読み取りとずんだもん音声によるフィードバックを行います．

## 動作概要

1. NFC リーダーに学生証をかざす
2. FeliCa から学籍番号を読み取る
3. 登録済みメンバーの場合，入室・退室を切り替えてずんだもんの音声を再生する
4. 未登録の場合はその旨を表示する

## 依存関係

### システムパッケージ

```bash
# Ubuntu / Debian
sudo apt install cmake libsfml-dev libnfc-dev
```

### Python パッケージ

`uv` を使って管理しています．

```bash
pip install uv  # uv が未インストールの場合
```

## USBデバイスの権限設定（Linux）

一般ユーザーが PaSoRi にアクセスできるよう，udev ルールを設定します．

```bash
# udev ルール作成
echo 'SUBSYSTEM=="usb", ATTRS{idVendor}=="054c", ATTRS{idProduct}=="06c1", MODE="0666", GROUP="plugdev"' \
    | sudo tee /etc/udev/rules.d/99-pasori.rules

# ルール反映
sudo udevadm control --reload-rules
sudo udevadm trigger

# ユーザーを plugdev グループに追加
sudo usermod -aG plugdev $USER

# グループ確認（plugdev が含まれていれば OK）
groups
```

> グループ変更を反映するには一度ログアウト・ログインが必要です．

### 動作確認

```bash
python3 -c "import nfc; nfc.ContactlessFrontend('usb')"
```

エラーが出なければ認識されています．

## ビルド

```bash
# リポジトリのルートで実行
uv sync                                              # Python 仮想環境と依存パッケージを準備

mkdir build && cd build
cmake -DPython_EXECUTABLE=../.venv/bin/python ..    # CMake 設定
make                                                 # ビルド
```

ビルドに成功すると `build/entry_system` が生成されます．

## 実行

```bash
# build ディレクトリから実行
./entry_system
```

または

```bash
# プロジェクトルートから実行（wav ファイルのパスが相対パスのため推奨）
./build/entry_system
```

カードをかざすと学籍番号が読み取られ，入室・退室に応じた音声が再生されます．  
終了するには `Ctrl+C` を押してください．

## メンバー登録

[database/db.h](database/db.h) の `lab_member_id` マップを編集して登録します．

```cpp
const std::map<std::string, std::string> lab_member_id{
    {"25S1008", "伊藤"},
    // {"学籍番号", "名前"} を追加
};
```

同じ学籍番号を `count_member_id` マップにも追加する必要があります．

```cpp
std::map<std::string, int> count_member_id{
    {"25S1008", 0},
    // 追加した学籍番号を 0 で初期化
};
```

## ディレクトリ構成

```
.
├── main.cpp              # エントリポイント（C++）
├── CMakeLists.txt        # ビルド設定
├── pyproject.toml        # Python パッケージ管理（uv）
├── src/
│   ├── nfc_reader.py     # FeliCa 読み取り（Python / nfcpy）
│   └── aplay.cpp         # 音声再生（SFML）
└── database/
    ├── db.h              # メンバー定義
    ├── updata_db.py      # DB 更新スクリプト
    └── wav/              # 音声ファイル（.wav）
```
