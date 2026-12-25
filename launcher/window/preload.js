// What Summit's own pages may ask the window to do.
const { contextBridge, ipcRenderer } = require('electron');

contextBridge.exposeInMainWorld('summitWindow', {
  readStatement: (url) => ipcRenderer.invoke('read-statement', url),
  openJudgePage: (url) => ipcRenderer.invoke('open-judge-page', url),
  openTerminal: () => ipcRenderer.invoke('open-terminal')
});
