الإصدار 1.8.1 يدمج مجلس 17C. استخدم AMA + 17C أو 17C + AMA للمداولة والتحكيم ضمن مسار AMA. يعمل التكامل من المراجع المرفقة، ويضيف خيار --17c في برنامج الإعداد نسخة 17C المستقلّة.

## Version 1.12.0 — Caveman response style (CM)

Use `AMA + CM` or `CM + AMA` to run AMA with concise chat responses. For a compound workflow, use a leading invocation such as `AMA + ECC + CM`. Commands, error strings, citations, numbers, units, conditions, and uncertainty stay intact. AMA continues governing scope, permissions, Truth Mode, and verification. Send `stop caveman` or `normal mode` to return to the usual style while AMA continues.

Install the AMA skill offline with `python scripts/setup.py --dest /path/to/agent/skills`. Add `--cm` to install the standalone `caveman` skill and activate it with `CM` alone. Use `--dry-run` to preview and `--force` for a backed-up update. Both skills require no API keys, hooks, or running service. Keep the installed folder structure intact and refresh the host’s skills catalog or open a fresh session. On a host without skill discovery, open AMA’s `SKILL.md` and the optional companion’s `SKILL.md` directly. AMA includes the CM rules for use when the companion is unavailable.

Source: [Caveman by Julius Brussee](https://github.com/JuliusBrussee/caveman/tree/95227c7c981aa64e97c2398cb3d704e2612fe4b7/skills/caveman), distributed with Apache 2.0 licensing and upstream notices. This release packages the writing skill.

## Version 1.11.0 — Blood programming integration (BL)

Use `AMA + BL` or `AMA + Blood` (also `BL + AMA` or `Blood + AMA`) for Blood programming. AMA automatically routes actual Blood work without changing other languages; bare explicit `BL` or `Blood` remains the standalone skill. `AMA + ECC + BL` and `AMA + 17C + Blood` compose existing workflows without duplicate managers. Follow the [Blood integration](references/blood-integration.md) for runtime preflight, tested baseline v0.0.26, test/check/lint/build gates and missing-runtime fallback. Blood is pre-alpha; no production crypto/TLS or speed claims are implied.

The core AMA upgrade contains the routing reference and works offline. To also copy a complete trusted local Blood skill, use `python scripts/setup.py --dest /path/to/agent/skills --blood-source /path/to/blood --dry-run`, then remove `--dry-run`. Use `--force` only for backed-up replacement. The installer does not install or download the compiler, Clang, or packages. Resolve the version-matched skill from the official Blood distribution separately. Existing non-Blood workflows are unaffected.

## Version 1.10.0 — ADHD ideation

Use `AMA + ADHD: Explore options for a public API that will evolve over time` or `ADHD + AMA`. ADHD widens the option pool across different frames, groups ideas by mechanism, screens traps, and develops the most promising options. AMA verifies factual premises and keeps ownership of the final decision.

Install or update from the repository root with `python scripts/setup.py --dest /path/to/agent/skills`. Use `--dry-run` to preview and `--force` for a backed-up update. Refresh the host’s skill catalog or open a new session. On a host without skill discovery, open the AMA `SKILL.md` and follow its ADHD reference directly. The core route requires no provider account, Node installation or separate skill. It uses parallel isolated agents when authorized and a single-agent procedure otherwise.

The optional upstream runtime is published as `adhd-agent@0.1.4` and requires Node.js 18+ and a configured provider. Its setup and usage are in the [upstream README](https://github.com/UditAkhourii/adhd/blob/2323530f91cf9e2a490ba6c77bf6c34fbdb402dc/README.md). AMA's offline installer validates and copies the bundled workflow and license.

Advance Hybrid Agent Orchestrator هو منسّق متقدم للمهام المعقدة؛ يحوّل الهدف إلى خطة، ويوزّع العمل على وكلاء متخصصين، ويتحقق من النتائج، ثم يدمجها في مخرج نهائي متكامل.

وظائفه الرئيسية:

تحليل طلب المستخدم وتحديد الهدف النهائي بدقة.
استخراج النطاق، القيود، المخرجات، الجمهور، اللغة والصيغة المطلوبة.
تحويل الهدف إلى شروط إنجاز قابلة للقياس والتحقق.
تصنيف المهمة إلى: سريعة، قياسية، معقدة، أو عالية المخاطر.
تقسيم المشاريع إلى:
Milestones: مراحل أو نتائج رئيسية.
Slices: قدرات صغيرة متكاملة.
Tasks: مهام تنفيذية محددة.
تعيين وكيل مدير مسؤول عن التخطيط والمتابعة والدمج.
اختيار أقل عدد كافٍ من الوكلاء المتخصصين.
تشغيل المهام المستقلة بالتوازي لتوفير الوقت.
تنفيذ المهام المترابطة بالتسلسل الصحيح.
إدارة التبعيات ونقاط التعارض بين المهام.
السماح بتواصل محدود ومنضبط بين الوكلاء.
تشغيل مجلس وكلاء للقرارات المهمة أو عالية المخاطر.
جمع عدة حلول مستقلة للمشكلة نفسها.
إجراء مراجعة عمياء للحلول لتقليل التحيز.
تقييم البدائل وفق الدقة، الأدلة، الجدوى، المخاطر والتكلفة.
دمج أفضل عناصر المقترحات في قرار نهائي واحد.
إدارة دورة تنفيذ مستمرة حتى يتحقق الهدف أو يظهر مانع حقيقي.
اكتشاف الدوران دون تقدم وإيقاف المحاولات غير المنتجة.
دعم تنفيذ المهام الطويلة عبر عدة جلسات.
حفظ حالة مختصرة تمكّن من استئناف العمل دون البدء من جديد.
إعادة تخطيط المراحل عند ظهور معلومات أو أدلة جديدة.
تشغيل نمط مرحلي يتوقف للمراجعة بين الخطوات.
تشغيل نمط ذاتي محدود بشروط توقف وصلاحيات واضحة.
تسجيل الافتراضات والقرارات والمخاطر والنتائج.
الفصل بين الحقائق، والاستنتاجات، والافتراضات، والتوصيات والتنبؤات.

وظائف البحث العلمي:

تحديد المشكلة والفجوة البحثية.
صياغة الأسئلة والأهداف والفرضيات.
تنفيذ مراجعة أدبيات موزعة على عدة مسارات.
مقارنة النظريات والنماذج.
بناء الإطار النظري والمفاهيمي.
تصميم المنهج الكمي أو النوعي أو المختلط.
تقييم أدوات جمع البيانات والعينة وخطة التحليل.
تحليل نقاط القوة والضعف المنهجية.
التحقق من المصادر والاستشهادات.
إعداد المقترحات والأوراق العلمية والتقارير الأكاديمية.
محاكاة مراجعة المحكمين قبل التسليم.
دمج نتائج الباحثين أو الوكلاء في نص موحد.

وظائف تطوير البرمجيات:

اكتشاف المتطلبات واستجواب النقاط غير الواضحة.
بناء لغة موحدة لمفاهيم المشروع.
إنشاء المواصفات الفنية والوظيفية.
تحويل المواصفات إلى تذاكر قابلة للتنفيذ.
إنشاء نماذج أولية لاختبار الافتراضات.
تحليل تصميم النظام والوحدات والواجهات.
تنفيذ الشيفرة على شرائح رأسية صغيرة.
تطبيق التطوير الموجّه بالاختبارات TDD.
تشخيص الأخطاء من خلال إعادة الإنتاج واختبار الفرضيات.
إجراء مراجعة مستقلة لجودة الشيفرة.
مراجعة مدى مطابقة التنفيذ للمواصفات.
تحسين المعمارية تدريجيًا دون إعادة كتابة غير ضرورية.
عزل الأعمال المتوازية لمنع تعارض التعديلات.
تشغيل اختبارات البناء والأنواع والوحدات والتكامل.
التحقق من وجود الملفات والربط الفعلي بين المكونات.

وظائف الجودة والأمان:

مراجعة اكتمال النطاق والمتطلبات.
التحقق من صحة الأدلة والمصادر.
فحص الاتساق المنطقي والمنهجي.
مراجعة الأمن والخصوصية والامتثال.
تصنيف المشكلات إلى حرجة، جوهرية، ثانوية أو استشارية.
إصلاح المشكلات الحرجة والجوهرية قبل التسليم.
منع الادعاء بتنفيذ اختبار أو إجراء لم يُنفّذ فعليًا.
عدم تثبيت أدوات أو إجراء Commit أو Push أو Merge دون تفويض.
إعداد تسليم نهائي يتضمن النتائج والقرارات والأدلة والقيود.
إنشاء Handoff يمكّن شخصًا أو وكيلًا آخر من متابعة العمل.

يمكن تشغيل المهارة باستخدام:

AMA
Advance Agents
advance multi agents
$advance-hybrid-agent-orchestrator

Truth Mode — التحديث الافتراضي (8 سبتمبر 2026):

- يعمل Truth Mode افتراضيًا في كل تشغيل لمهارة AMA.
- يميّز بين الحقيقة المتحققة، والاستنتاج المدعوم، والافتراض، والتنبؤ، والتوصية، والادعاء المتنازع عليه، والمعلومة غير المتحققة.
- يمنع اختلاق الحقائق والمراجع والاقتباسات والبيانات والإحصاءات ونتائج الأدوات والاختبارات أو ادعاء تنفيذ إجراءات لم تُنفذ فعليًا.
- يفرض ملفًا صارمًا تلقائيًا لأي بحث علمي أو أكاديمي: التحقق من هوية المراجع، توافق الادعاء مع المصدر، سلامة المنهج والإحصاءات، وعدم اختلاق الإفصاحات البحثية أو أرقام الأخلاقيات أو التمويل أو معدلات الاستجابة.
- ينتقل Truth Mode إلى جميع الوكلاء الفرعيين والمراجعين والقضاة والمركّبين، مع تحقق مستقل من المدير قبل الدمج النهائي.
- يعمل بأسلوب محايد للأدوات وقابل للنقل بين ChatGPT وCodex وAPI Agents وأي وكيل آخر؛ وعند غياب أداة التحقق يجب التصريح بالحدود بدل محاكاتها أو الادعاء باستخدامها.
- المرجع التفصيلي: references/truth-mode.md


Release 1.1.0 includes Storm research synthesis and evidence-preserving natural-voice editing. Full guidance is in README.md and references/storm-research.md and references/natural-voice-profile-ar.md. Companion packages: 5-agents-storm and evidence-preserving-editor. No new runtime is required.

AMA + HCO compresses captured tool outputs locally. See references/headroom.md for requirements, fallback and evidence checks.
