# تقرير فحص OctopusEAX

المستودع: https://github.com/ALMASONYH/OctopusEAX (آخر نسخة، يوم 2026-10-20)
الإصدار الجاهز: build.rar  → OctopusEAX.exe  (SHA-256: 6c1758ea8aff65a6f69bfab05752a343077bdffae6873ac1d83dbaa00dc1fc19)

الفحص كان ثابتاً (static) فقط: ما شغلت أي ملف، والـ exe لويندوز أصلاً.

## الخلاصة
ما لقيت برمجية خبيثة ولا سرقة بيانات. لكن فيه 3 نقاط ضعف/مخاطر.

## اللي فحصته وطلع نظيف
- ما فيه اتصال بأي سيرفر خاص: كل الروابط في الكود والـ exe هي vb-audio.com و github.com/yt-dlp و abolhb.com (رابط يفتح فقط لما تضغط عليه).
- ما فيه webhook ولا Telegram ولا Pastebin ولا عناوين IP، لا في الكود الحالي ولا في أي commit قديم (فحصت كل التاريخ).
- ما فيه keylogger ولا حقن في عمليات ولا قراءة ذاكرة: الـ hotkeys كلها RegisterHotKey الرسمية.
- ما فيه كود مشفر أو مخفي في النسخة الحالية. الصورتان المدمجتان في الـ exe (octopus.png و dsaffe.png) مطابقتان بالبايت لملفات المستودع.
- الـ exe: بنفس الاستيرادات اللي يتوقعها الكود (urlmon للتنزيل، wintrust للتحقق من توقيع VB-Cable)، وما فيه VirtualAlloc/WriteProcessMemory/sockets.
- التشغيل التلقائي مع ويندوز (Run key) اختياري ويشتغل بس لما تفعّله.

## المخاطر
1. **تنزيل yt-dlp.exe بدون تحقق (متوسط).**
   البرنامج ينزّل yt-dlp.exe من github (latest) ويتحقق فقط من الحجم وأن الملف يبدأ بـ MZ، ثم يشغّله. لو انخطف الحساب/الإصدار، أو اعتُرض التنزيل، يتنفذ ملف غريب عندك.
   الحل: ثبّت رقم إصدار محدد وقارن SHA-256 من موقع yt-dlp الرسمي قبل التشغيل، أو خلّ المستخدم يحط yt-dlp.exe بنفسه. ما قدرت أجيب الـ hash من هنا (الوصول لصفحة الإصدارات انحجب)، فما حطيته.
2. **مجلد الأدوات في C:\ProgramData (متوسط، محلي).**
   أي مستخدم ثاني على نفس الجهاز يقدر يزرع yt-dlp.exe مزيف، وإذا شغّلت البرنامج كمدير ينفذ بصلاحياتك. **تم إصلاحه** في النسخة المرفقة: صار المجلد في %LOCALAPPDATA% الخاص بك (غير مختبر بالبناء، تعديل 3 أسطر في src/playback/clip_util.hpp، وهو في SECURITY.patch).
3. **ما أقدر أضمن أن الـ exe الجاهز مبني من هذا الكود (تحذير).**
   الاستيرادات والموارد تطابق الكود، لكن هذا مو إثبات. الأضمن: ابنِ البرنامج بنفسك من المصدر (Visual Studio، Release x64) ولا تستخدم build.rar.

## ملاحظات إضافية
- تاريخ المستودع يوضح أنه كان فيه نظام تراخيص (ربط بمعرّف الجهاز عن طريق MachineGuid ومعلومات الـ BIOS، وتشويش للنصوص، وكشف debugger) ومولّد مفاتيح. انحذف من النسخة الحالية، وما شفت فيه إرسال لأي بيانات. لو نزّلت إصداراً قديماً من الـ releases فهو يحتوي هذا النظام.
- التنصيب الأولي لـ VB-Cable يشغّل المثبّت بصلاحيات مدير بعد التأكد أن توقيعه يحتوي "vb-audio" أو "burel". التحقق بالاسم فقط، وهو مقبول لكن ليس الأقوى.

## قبل ما تستخدمه
1. ابنِ من المصدر المرفق.
2. لا تفعّل ميزة رابط الصوت (yt-dlp) إلا لو تحتاجها.
3. نزّل VB-Cable يدوياً من vb-audio.com بدل التنصيب التلقائي إذا تفضّل.

## Safe build (no-cable) changes
- Removed the VB-CABLE auto-download, unzip, elevated installer launch and the `--install-cable` entry point.
- Removed the yt-dlp download and the external process launch (web-page links are not supported; direct audio files and links still are).
- Removed the schtasks probing/deleting; the Run-key startup toggle is kept.
- The program no longer renames Windows audio endpoints and never prompts for a cable.
- No urlmon/wininet linkage; no network code remains for downloads.
- The app works on the real microphone; effects can be heard on the chosen speakers/headphones. Other apps only hear effects if the user routes output to a virtual cable they install themselves.
