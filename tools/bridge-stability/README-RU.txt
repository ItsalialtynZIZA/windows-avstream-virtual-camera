AvCam Bridge Stability — отдельная оптимизация видеомоста
=======================================================
Состав: AvCamPhysicalBridge.exe + Install-Bridge.ps1.
Предназначено только для уже установленной AvCam (не ставит драйвер или DLL).
Оригинальная AvCamDualCameraDeviceMft.dll НЕ меняется.

Изменения:
- OBS 1280x720 NV12 копируется напрямую без BGRA->NV12 повторного кодирования.
- Для других размеров сохраняется прежнее преобразование.
- Логи каждые 900 кадров показывают MaxObsFrameGapMs, GapsOver66Ms,
  GapsOver120Ms, MaxPublishWorkMs, SlowWorkOver33Ms, DirectNv12Frames.
- Источник MJPEG и ABI общей памяти не меняются.

Установка для C:\AvCam-13D3-56A8:
1. Останови OBS Virtual Camera и старый Bridge (Ctrl+C).
2. Распакуй архив в любую ОТДЕЛЬНУЮ папку, не поверх рабочего AvCam.
3. PowerShell от имени администратора из папки распаковки:
   powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\Install-Bridge.ps1 -Action Status
   powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\Install-Bridge.ps1 -Action Install
4. Запусти OBS Virtual Camera и C:\AvCam-13D3-56A8\AvCamPhysicalBridge.exe.
5. При ухудшении останови Bridge и выполни:
   powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\Install-Bridge.ps1 -Action Rollback

Bridge является экспериментальным и не гарантирует устранение замерзаний
в Deep Live Cam, OBS или клиенте браузера. На другие ноутбуки не влияет.
