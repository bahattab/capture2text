# Natural Writing Edit

Use this reference only after the substantive content has passed its applicable evidence, methodology, and correctness gates. It independently adapts general editing ideas from AI-Text-Humanizer-Protocol; it does not reproduce or invoke that prompt.

## Companion skill routing and hand-off

The preferred implementation is the installed skill whose frontmatter name is `evidence-preserving-editor`. Resolve it from the current skill catalog or available skill roots, then read its SKILL.md and `references/full-prompt-ar.md`. On portable installations the companion may be a sibling directory; reconciled installations may use an opaque directory name. Do not hard-code either layout. Its prompt is the complete editable protocol, including Arabic/Word, research/statistics, and optional provenance assessment.

Input contract: source draft, audience/register, protected propositions and values, verified terminology/citations, permitted structural changes, and requested output mode. Default to editing only. Output contract: final prose plus necessary unresolved issues; keep the preservation result internal unless review is requested or a material problem must be disclosed.

For the user-requested natural-voice profile, also read [natural-voice-profile-ar.md](natural-voice-profile-ar.md). Its targeted word exclusions and rhythm/cleanup rules specialize the general advice below while preserving protected content. Run after substantive review and before hand-off. New evidence or methodology problems return to their owner; do not silently correct them. Check semantic scope as well as literal values. Avoid repeated full rewrites, random rhythm, word bans, invented personality, and fabricated detector scores. Do not call AMA from the companion or chain it recursively with Humanizer.

For a requested origin assessment, report what was actually inspected, clues versus verified records, and the scope/limits of each conclusion. A style pattern or detector percentage does not prove identity or whole-document generation. Never claim a scan without executing it. Do not upload text to a detector automatically.

No package installation, API key, external detector, or extra agent is needed for editing. If the companion cannot be resolved, continue with the complete fallback below. Do not invent an invocation or add a setup gate for optional tools.

## Establish the editing contract

Identify:

- language, audience, genre, and required formality;
- whether the user wants light editing, substantial rewriting, or voice calibration;
- content that must remain verbatim;
- terminology, citations, quotations, numerical values and units, actors, negation, conditions, exceptions, modality, causal scope, uncertainty, and formatting that must be preserved;
- an authorized writing sample, if supplied.

When no sample exists, use clear, direct prose appropriate to the genre. Do not manufacture a personal persona.

## Diagnose patterns

Flag only patterns that genuinely weaken the text:

- unsupported claims of importance or broad significance;
- promotional adjectives and inflated praise;
- vague authorities such as “experts say” without attribution;
- generic introductions, conclusions, transitions, or future-outlook sections;
- repeated ideas, synonym cycling, false contrasts, and forced groups;
- abstract nouns where a concrete subject and verb would be clearer;
- uniform sentence rhythm or needlessly complicated syntax;
- excessive headings, boldface, asides, dashes, or list fragments;
- chatbot residue, unnecessary apologies, or offers to continue.

These are diagnostic signals, not absolute bans. Retain a construction when it is accurate, conventional for the genre, or improves comprehension.

## Rewrite in priority order

1. Preserve the proposition: facts, claims, qualifications, relationships, and intended stance.
2. Preserve evidence: citations, quotations, numbers, dates, definitions, and source attribution.
3. Fix logic and reference: make actors, antecedents, causal limits, and transitions explicit.
4. Remove redundancy and unsupported emphasis.
5. Replace vague or inflated language with concrete wording supported by the source.
6. Vary rhythm naturally without adding fragments, errors, tangents, or fake spontaneity.
7. Match the requested voice and document conventions.
8. Read the result once for meaning and once for deletion.

## Apply genre rules

### Academic and research writing

- Preserve technical terminology and cautious claims.
- Do not add first-person opinions, humor, emotion, or anecdotes unless the methodology or target journal supports them.
- Retain passive voice where the actor is unknown, irrelevant, or conventionally backgrounded.
- Never weaken citations or turn a qualified finding into a universal claim.

### Professional and policy writing

- Lead with the decision, evidence, implication, or requested action.
- Use named owners, dates, thresholds, and next steps when the source provides them.
- Keep legal, compliance, and governance qualifications intact.

### Technical writing

- Preserve identifiers, commands, API names, schemas, error messages, and normative keywords.
- Prefer operational steps and testable outcomes over rhetorical flourish.

### Conversational or persuasive writing

- Permit personality and first person when authorized.
- Keep claims truthful and distinguish experience, opinion, and evidence.

## Run the preservation audit

Compare source and revision:

- Have any claims, numbers, dates, citations, quotations, names, or constraints changed?
- Was uncertainty removed or certainty added?
- Did the revision invent a source, example, emotion, opinion, or experience?
- Was a necessary technical or academic convention removed?
- Does every paragraph have a purpose and every attribution identify a real source when available?
- Does the final text sound natural because it is clear and specific, rather than because errors were deliberately inserted?

Correct every material drift before delivery. Provide only the final revision unless the user asks for tracked changes, a diagnostic report, or before-and-after comparison.

## Arabic preservation test cases

Use these examples to calibrate the Arabic preservation audit. When evaluating a change to the editing workflow, apply the same cases and criteria to the baseline and candidate. In ordinary editing, apply only the checks relevant to the user's text. The examples are synthetic and carry no factual or legal authority.

| Case | Source text | Pass criteria | Example of a failing rewrite |
| --- | --- | --- | --- |
| Academic association and scope | تُشير النتائج إلى ارتباطٍ بين ساعات التدريب والأداء لدى أفراد العيّنة. | Keep the association, both variables, the sample scope, and the qualified claim. | يُؤدّي التدريب إلى تحسّن الأداء لدى جميع الموظّفين. |
| Statistics and attribution | بلغ المتوسّط 3.8 من 5، وكان فاصل الثقة 95% بين 3.5 و4.1 (الجدول 2). | Keep the statistic, scale, confidence level, both bounds, and the source pointer. | بلغ المتوسّط نحو 4 من 5 (الجدول 3). |
| Condition and exception | يجوز تقديم الطلب خلال عشرة أيّامٍ من تاريخ التبليغ، إلّا إذا قرّرت الجهة تمديد المهلة. | Keep permission, the deadline, its starting point, the decision-maker, and the extension exception. | يجب تقديم الطلب خلال عشرة أيّامٍ من صدور القرار. |
| Official decision and responsibility | أوصت اللجنة بتأجيل التنفيذ إلى حين اعتماد الميزانيّة. | Keep the committee as the actor, the recommendation as its action, and budget approval as the condition. | قرّرت اللجنة تأجيل التنفيذ. |

Score each case as pass when every protected element is preserved, fail when a protected element changes, or pending when the case is untested. A material mismatch requires a targeted repair and a recheck. Preserve a short reason for each failure. Assess clarity separately and use the same criteria across both versions.

## Integrity boundary

This workflow improves readability and voice. It must not be represented as a reliable way to determine, prove, conceal, or alter authorship. Refuse requests whose primary purpose is evading academic integrity checks, disguising plagiarism, or making deceptive authorship claims. Offer transparent editing, citation repair, originality review, or disclosure-compliant assistance instead.

