# 衔日  ·  SUNBEARER

一头鲸游向落日。海平面以下，夜晚才刚刚开始。

[放映厅](https://sunbearer-genesis.vercel.app)　[高清原片](https://sunbearer-genesis.vercel.app/film.mp4)　[双版本同步播放](https://sunbearer-genesis.vercel.app/compare.mp4)

![鲸与落日](site/poster.jpg)

一部为耳机和宽银幕创作的无对白动画短片。2 分 04 秒，1920 × 1080，30 fps，画幅内嵌 2.21:1 遮幅。所有活动画面由 C++ 逐帧计算。配乐和拟音由 Python 合成，使用随仓库提供的 CC0 单音。网站采用开放字体，许可随字体存放。

## 在本地生成

在 Debian 13 上安装 g++、make、libcairo2-dev、fonts-noto-cjk、FFmpeg（含 libx264）、Python 3 和 venv。在仓库根目录运行以下命令。建议预留 2 GB 磁盘空间。

```bash
python3 -m venv .env
source .env/bin/activate
python3 -m pip install numpy==2.3.5 scipy==1.17.0
bash render.sh
bash compare.sh
python3 -m http.server 3000 -d site
```

第一个脚本生成 build/score.wav、四段带声样片、build/Sunbearer.mp4 和网站资源。第二个脚本可选，它重绘试片并使用同一条终版音轨。只看单帧可执行 `make && build/gen 1920 66.05 1 30 1 png`，输出在 build/0000.png。参数依次为宽度、起始秒、帧数、帧率、版本、可选 PNG 开关。省略开关时输出 BGR0 原始流。种子与时间固定，不同字体、Cairo 和编码器版本仍可能改变像素及码流。

## 镜头与声音

|秒|镜头|动作设计|
|---|---|---|
|0–18|海面|远山分四层横移，日轮消失后视点越过水线|
|18–34|下潜|上行气泡、下坠光体与逆向鱼群各有速度，下一镜以峡谷缩小日轮|
|34–47|迎面|鲸吻先切入，蓝雾逐渐减弱，身体越过前后两层鱼群|
|47–57|开眼|从闭合的眼睑推向虹膜，反光移至下一镜太阳的位置|
|57–70|衔日|66 秒玻璃音、竖琴与低鼓叠加，鲸首随负荷下沉再托起|
|70–91|上浮|两段加速，鱼群按螺旋相位分到鲸前和鲸后|
|91–110|越界|水面刻线逐渐变亮，短暂收声后破水，日轮脱离鲸吻|
|110–124|回答|幼鲸加入，两个不同音高的呼唤相继出现|

[参考研究](STUDY.md) · [配器、采样来源和音频测试](orchestra/README.md) · [审片笔记](REVIEW.md)

## 工程

genesis.cpp 管理画幅、渐变、太阳、海藻和鲸。沿鲸身纵轴传播的波驱动尾柄，尾鳍按局部切线旋转，胸鳍和眼睑另有相位。喉褶、皮肤划痕及眼部高光随局部坐标一起移动。sea.h 编排水下场面，coast.h 负责岸线、跃出和字幕。鱼群和浪花是带深度顺序的平面绘画，水面不求解流体方程。胶片颗粒在合成后加到彩色画幅。

网站是 site/ 下的纯静态文件。线上版由 Vercel 在构建时下载指定的 GitHub 提交并提取该目录。更改仓库后需要重新部署。

## 取得高码率母版

[下载母版分卷与原始试片 ZIP](https://github.com/reikaa0721/PROJECT-GENESIS/archive/refs/heads/master-files.zip)。解压后在含有 join.sh 的目录执行 `bash join.sh`，需要 cat 和 sha256sum。Windows 命令提示符下也可以执行 `copy /b Sunbearer.part-aa+Sunbearer.part-ab+Sunbearer.part-ac+Sunbearer.part-ad+Sunbearer.part-ae Sunbearer.mp4`。成品大小为 220,203,155 字节。只想看电影可直接打开上方高清链接。
