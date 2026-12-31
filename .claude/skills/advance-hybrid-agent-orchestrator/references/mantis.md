# Defensive security review in AMA

Use for threat modeling, static source review, secure configuration advice and remediation verification. Start with the owner's provided code, configuration or design. Name the relevant trust boundary and evidence, describe the defect without constructing an exploit, and suggest a targeted correction. Review the diff and run ordinary tests that verify intended behavior or the security invariant, such as an authorization unit test using program-level fixtures.

Distinguish source inspection, regression tests and independent review. Do not label self-review independent or infer live-system security from static findings. AMA and 17C do not invoke attack, exploit reproduction, intrusion or unattended offensive workflows, including in lab environments. Do not launch the upstream Mantis harness from this route. No credentials or additional runtime are required for the portable review.
