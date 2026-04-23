# ターターエムディーディー
## 概要
モータードライバをドライブする基板(MDD:エムディーディー)を制御する為のプログラムです。
## 開発
高知ロボ研
## 環境
OS
 Linux Mint 22.1 Xia  
 Windows11
マイコン  
 NUCLEO-F446RE  
 ## 導入方法(要改良)
mainリポジトリを適当なフォルダ内にcloneしてください。  
CubeIDEで好きなワークスペースを選び起動します。
File/Importを選択すると、
![import](image/1.png)
の画面が開くので、青色にハイライトされている、Existing Projects into Workspaceを選択し、Nextを選択します。
![import2](image/2.png)
の画面が開くので、Select root directoryでmainリポジトリをcloneしたフォルダを選択してください。読み込みが始まるので、読み込みが終わるまで待機し、Finishを選択します。
![import3](image/3.png)
の画面が表示され、プロジェクトにアクセスできたら導入完了です。
※ Linux環境では書き込み時にエラーが出る場合があります。


## 機能
エンコーダを用いて4個のモーターをpid速度制御する機能があります。(将来的にはサーボ制御も実装する予定です)
## License
This project uses MIT License.
STM32 HAL/CMSIS drivers are provided by STMicroelectronics and licensed separately.



