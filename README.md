# ClassUnited 数字人助手

一个基于 Qt/C++ 的桌面数字人助手示例项目，包含 AI 对话、动画状态切换、语音合成、语音识别、音乐搜索播放和天气查询等模块。

## 功能概览

- AI 对话：支持 DeepSeek / OpenAI-Compatible 接口配置。
- 数字人动画：根据思考、回答、听歌、天气等状态切换动画。
- 语音合成 TTS：可将 AI 回复转换为语音播放。
- 语音识别 STT：点击语音输入后录音，停止后将识别文本送入聊天流程。
- 音乐服务：支持在线音乐搜索与播放。
- 天气服务：支持天气、预报、空气质量等信息查询。
- 本地设置：API Key 和 Token 通过设置界面写入本机配置，不随仓库发布。

## 环境要求

- Qt 6.x
- C++17 编译器
- qmake
- Qt 模块：Core、Gui、Widgets、Network、Multimedia

## 构建方式

```bash
qmake classunited.pro
make
```

Windows + Qt Creator 用户也可以直接打开 `classunited.pro` 后选择对应 Kit 构建运行。

## 本地配置

首次运行后进入"设置"页面填写自己的服务凭据：

- AI API Key / Base URL / Model
- 音乐 API Token
- 天气 API Key
- TTS Token
- STT Token

本仓库不包含任何真实 API Key 或 Token。请不要提交 `config.ini`、`.env`、日志文件或 IDE/Claude 本地配置。

## 语音识别使用方式

1. 在设置页填写 STT Token。
2. 回到聊天页，点击"语音输入"开始录音。
3. 再次点击"停止输入"结束录音并发起识别。
4. 识别到的文字会自动进入聊天处理流程。

如果未配置 STT Token，应用会提示先在设置中填写语音识别 Token。

## 安全说明

- 仓库已忽略构建产物、本地 IDE 配置、Claude 本地设置、日志和常见密钥文件。
- 日志系统会对常见敏感字段做脱敏，例如 `token`、`m_token`、`apiKey`、`secret`、`password` 和 `Authorization: Bearer`。
- 如果你曾经把真实 Token 提交进 Git 历史，请到服务商后台撤销或轮换该 Token；仅删除当前文件中的字符串不能保证历史安全。

## 目录结构

```text
src/          核心 C++ 源码
resources/    Qt 资源文件、动画和样式
tests/        单元测试
docs/         项目讲解与开发文档
```

## 发布建议

如果需要发布可执行文件，请使用 GitHub Releases 上传打包产物，不要把 `release/`、`debug/`、`build/` 目录提交到源码仓库。
