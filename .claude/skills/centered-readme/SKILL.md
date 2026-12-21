---
name: centered-readme
description: Create or restyle README files for your repositories with a centered header, official logos, and English and Korean navigation. Use for new project READMEs, header updates, or event and workshop READMEs.
---

# Centered README header

Center the title, one-sentence purpose, optional logos or badges, and language navigation. Keep the README body left-aligned. When the request covers only the header, preserve the body.

## Language defaults

- For a new README pair, use English in `README.md` and Korean in `README-ko.md`. Follow the user's explicit language choice or the established repository convention when either differs.
- Put **English** / [한국어](README-ko.md) in the English header and [English](README.md) / **한국어** in the Korean header. Add navigation when the linked edition exists.
- Match headings by purpose and keep commands, version requirements, sketch paths, and checklist links consistent. Link to the corresponding setup guide where available. Label the language of any shared guide or record that has only one edition.

## Header template

```markdown
<div align="center">

# <owner>/<repo>

<One sentence about what readers can do here.>

**English** / [한국어](README-ko.md)

</div>
```

- Add a logo inside the centered block when it helps identify a tool, board, or manufacturer used in the project. Use an official asset and follow its usage guidelines. Give it meaningful alt text and link to the relevant official page. For two marks, display them side by side at a similar visual size, keeping each aspect ratio. If a board has no dedicated logo, use the manufacturer mark with alt text that names its role.
- Prefer relative paths to permitted local copies of assets. An official stable URL is also suitable when local redistribution is restricted. Omit logos that have no relevant official asset.
- Use badges that reflect the repository's actual workflow, release, license, or registry. Link only to destinations that exist.

## Event and workshop READMEs

Lead with the activity's purpose and what participants will do or observe. Provide a quick route to pre-session setup, hands-on steps, and the record of results. Keep longer setup and troubleshooting in `docs/` when useful, and link to a workshop log for checks, observations, and pending work. Use [the NU-40 DK example](references/nu40-dk-workshop.md) when drafting this layout.

Before finishing, check both language switches, local paths, section anchors, badge targets, and logo references. Preview the centered header when practical.
