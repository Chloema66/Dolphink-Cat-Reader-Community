# 小猫背词机 · Dolphink Cat Reader

![三方阅读、AI 对话、AI 录音、电子书和单词卡](cats.svg)

**用墨水屏背你正在学的语言。** 德语只是示例，你也可以用英语、法语、日语等语言制作词卡，释义和例句翻译也可以用你熟悉的语言。

先看单词，想一想，再按拨轮看答案。已经认识的词，向下拨就能继续。词卡和复习记录都在本地，背词不用云端 AI。

**非官方开发预览** · Waveshare ESP32-S3-ePaper-3.97 竖屏 Dolphink Reader · [下载固件与版本说明](https://github.com/Chloema66/Dolphink-Cat-Reader-Community/releases) · [反馈问题](https://github.com/Chloema66/Dolphink-Cat-Reader-Community/issues)

## 可以用自己的词表吗？

可以。**当前版本需要把词表编译进固件，暂不支持直接向阅读器上传词表。** [下载的预览版](https://github.com/Chloema66/Dolphink-Cat-Reader-Community/releases)内置 12 张德语示例卡，界面为中文，首页入口仍叫「德语背词」。

| 示例语言 | 正面 | 翻译 | 搭配 |
| --- | --- | --- | --- |
| 英语 | the deadline | 截止日期 | meet a deadline |
| 法语 | la réunion | 会议 | reporter une réunion |
| 日语 | 確認する | 确认 | 予定を確認する |

[多语种词表模板](examples/multilingual.tsv)包含完整六列和双语例句。可以用不同单元区分语言。实际能显示哪些字符取决于设备字体，建议先用几张卡测试特殊字符。

## 试背第一张德语示例卡

从小猫首页进入「德语背词」，选择 **Im Büro**，第一张是 *der Entwurf*。回想它的意思，再按一下看「草稿」、搭配 *einen Entwurf prüfen* 和例句。第二组 **Unterwegs** 用来练习换乘和出行。三方阅读入口保留。

| 页面 | 上拨 | 按下 | 下拨 |
| --- | --- | --- | --- |
| 单元 | 上一个 | 进入 | 下一个 |
| 正面 | 无操作 | 翻面，长文本先换页 | 直接记住 |
| 背面 | 不会 | 换页 | 记住 |

短按 BOOT 返回。需插入可写 TF 卡并校准系统时间。不会的词 10 分钟后到期，连续记住的词依次间隔 1、3、7、14、30、60 天。到期词优先，当前卡片不会被计时器打断。剩余包括新词和到期词，「会 / 不会」按最近一次评分统计。

## 下载前先看

- **v0.1.0-beta.1** 提供小猫首页、离线复习、上次单元及进度恢复、分段答案和正面快速评分。内置 [12 张原创卡片](cards.tsv)。社区版没有完成实机验证，不适合直接用于唯一的日常设备。
- 下载 Releases 中以 Cat-Reader 开头的 ZIP。解压后在该目录执行 `shasum -a 256 -c SHA256SUMS`。只有应用镜像，**不能按整机固件写到地址 0**。没有通用的一键安装器。
- 操作前核对板型、显示方向、引导器、分区表、应用分区容量和资源兼容性。先备份自己的闪存和 TF 卡，并确认有可用的恢复方法。只有在确认设备支持应用分区升级时，才使用对应的升级工具写入备用应用槽。保留原厂槽，验证新镜像后再切换。出现异常按设备的恢复流程选回原厂槽。无法确认时请勿刷写。
- 沿用上游联网功能。开机仍检查更新，但暂停自动安装原厂升级，安全修复需要手动跟进。上游服务及第三方账号依各自服务条款使用。

## 自己做词卡

1. 复制[多语种模板](examples/multilingual.tsv)或[德语示例](cards.tsv)。每行一张卡，按顺序填写 **单元、单词或短语、翻译、常用搭配、例句、例句翻译**。
2. 用 UTF-8 保存为 `cards.tsv`，替换项目根目录下的同名文件。用 Tab 分列，不加表头。六列均需填写，单元名相同的卡自动归组。每行最多 1,500 字节，支持 1–24 个单元、最多 500 张卡，实际容量取决于编译结果。
3. 任选一种方式构建。私人词表请在本地按下方步骤编译。若词表可以公开，可以在自己的公开 fork 里上传并替换 `cards.tsv`，再从 Actions → Community Reader → Run workflow 手动构建，完成后下载 `community-reader`。

**词表会打包进固件。** 请勿把私人词表或无权分发的教材上传到公开仓库，也不要分享包含这些内容的固件。进度保存在 TF 卡根目录，以词表摘要前八位命名的 .LOG 和 .POS 文件中。修改词表会使用新进度，旧记录保留。

## 从源码构建

仓库包含补丁、图标、复习逻辑和测试。使用 Python 3、C++17、Git、Docker 和 shasum。首次在干净的本仓库目录中运行以下命令，构建脚本会修改 upstream 工作副本。

```bash
sh test.sh
git clone https://github.com/Dev-dolphink/dolphink-esp32.git upstream
git -C upstream checkout --detach 448f4ef38d288565b3e3679262f3a92ae493dffe
bash build.sh
```

输出在 dist/。编译环境为 ESP-IDF v5.5.5，镜像大小限制为 4,128,768 字节。新版本会在 Releases 标出适用设备和变化。

## 许可与贡献

基于 [Dolphink 固件](https://github.com/Dev-dolphink/dolphink-esp32/tree/448f4ef38d288565b3e3679262f3a92ae493dffe) 二次开发，感谢小智 ESP32、CrossMux 和上游贡献者。项目代码沿用 [MIT](LICENSE)，参见[第三方声明](THIRD-PARTY-NOTICES.md)。提交问题请附板型、版本和复现步骤，请勿附带密钥、设备备份或账号信息。
