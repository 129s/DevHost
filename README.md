# DevHost

DevHost 是一个热重载游戏框架

进度
- [x] 创建host窗口
- [x] 用tcc内存模式实现热重载
    - [x] 遍历src文件进tcc
    - [x] inotify监听文件变动 
    - [ ] debounce
- [x] host侧api设计
- [ ] 用户侧framework api设计
- [ ] PX 像素画编辑器开发
    - [ ] PXA 资产格式设计
    - [ ] 资源序列化和读取
        - [ ] atlas打包逻辑

低优先级的todo
- [ ] 造arena轮子
- [ ] 跨平台的src监听
