# 《衔日》创作手记 · 海面有多重

鲸顶起太阳的瞬间，怎样让人感到它花了力气？先把这件事拆成三个可以在画面上查验的问题。太阳下沉时，水里有什么东西朝反方向运动？接住太阳时，鲸尾比吻端晚多久转向？等鲸跃出水面，观众还能不能认出先前那片海？

以下是创作前的参考研究与审片建议。预告片按时间取样，剧照按发行方编号查阅，实验短片参考加拿大国家电影局的制作说明。工程没有收录这些作品的影音。

## 一口气可以持续多少秒

在 Steam 商店公开的 HLS 预告中，取 640 × 360 画面，FFmpeg 以每两秒一帧生成接触表。另将音轨混合至单声道 16 kHz 浮点 PCM，每秒计算一次均方根电平。下表时间为近似值，电平只用来比较同一条预告内部的起伏。两秒的采样间隔无法确认精确剪切点。

| 来源 | 画面与声音 | 给《衔日》的提示 |
| --- | --- | --- |
| [ABZÛ · ABZU Game Trailer](https://store.steampowered.com/app/384190/ABZU/) · 约 17–29 秒 | 亮绿的海藻林后出现黑场，再进入金色水域。19–20 秒为 −26.4 dBFS，20–21 秒升到 −18.1 dBFS。约 27–29 秒，鲸腹的线条斜跨蓝色画幅，潜水者几乎缩成短划。 | 让明度变化和音轨电平变化互相借力。要留一个熟悉的小尺度，观众才会感到鲸之大。鱼群让路后仍可留一两尾贴身同行。 |
| [GRIS · Launch Trailer](https://store.steampowered.com/app/683320/GRIS/) · 约 41–55 秒 | 月轮前的雕像逐渐破碎，脸部近景占据了画面中央，接着只剩黑。41–42 秒约 −22.6 dBFS，53–54 秒达 −15.9 dBFS。黑场初段的声音仍很强。 | 剪切可以沿着目光走。上一镜眼中的反光和下一镜悬浮的太阳可以共用一个位置。光消失以后，声音还可以继续讲故事。 |

预告版本可按 Steam 商品接口核对。[ABZÛ](https://store.steampowered.com/api/appdetails?appids=384190) 取**ABZU Game Trailer**（256666154），[GRIS](https://store.steampowered.com/api/appdetails?appids=683320) 取 **Launch Trailer**（256738119）。以上是画面抽样与音轨测量，未据电平推断具体乐器。

## 把海水画成有重量的东西

- [《红海龟》官方剧照](https://www.ghibli.jp/works/red-turtle/)中的 [021](https://www.ghibli.jp/gallery/redturtle021.jpg) 把游泳者与海底的影子拉开，间隙本身就说明了水深。[037](https://www.ghibli.jp/gallery/redturtle037.jpg) 让水面横过画幅顶端，人物下方是一整片空蓝。[045](https://www.ghibli.jp/gallery/redturtle045.jpg) 只用一小个人就称出了绿浪的分量。审看深海段时，可以把画面缩小到邮票大小，看水面、鲸和太阳能否各自读清。
- [《悬崖上的金鱼姬》官方剧照](https://www.ghibli.jp/works/ponyo/)中的 [025](https://www.ghibli.jp/gallery/ponyo025.jpg) 用竖向水柱切开几层横向海面，最下方的小艇仍然完整可读。[029](https://www.ghibli.jp/gallery/ponyo029.jpg) 让道路和浪头的斜线挤向同一个远点。破水段可以让浪头、光柱和鲸身的方向短暂相争，高潮后再把海平线放平。
- [葛饰北斋《神奈川冲浪里》，大都会艺术博物馆 JP1847](https://www.metmuseum.org/art/collection/search/45434)。从馆藏图看，弯曲的浪壁围出一片可以容纳远山的天空。大弧边缘逐级拆成小钩，水花仍能辨认出母浪的方向。画浪时先确定哪块天空一定要空着，再安排泡沫的疏密。

## 让声纹成为画纹

加拿大国家电影局对 [Evelyn Lambart 与 Norman McLaren 的《Begone Dull Care》](https://www.nfb.ca/film/begone_dull_care/) 的介绍，记录了两人直接在胶片上作画，以线条、色彩变化回应 Oscar Peterson Trio 的演奏。[McLaren 的《Synchromy》](https://www.nfb.ca/film/synchromy/) 又把光学声轨的节奏图形转移到画面区。这里借一个制作问题来检验音画联系。遮住鲸身只看刻线，能否辨出哪一刻是吸气，哪一刻是发力？若看不出，可试着让线条间距、局部明暗与乐句共用同一次渐强，把最响的重音留给真正改变运动方向的时刻。
