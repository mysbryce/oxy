import { type ReactNode, useEffect, useState } from "react";
import type { Part } from "./code.ts";
import type { Words } from "./content.server.ts";
import { Icon } from "./icon.tsx";
import { type Block, type Code as CodeBlock, type Picture, plain } from "./markdown.ts";
import { Say, Text, To } from "./words.tsx";

const PICTURES = import.meta.env.BASE_URL + "assets/";

/** The text of a page. */
export function Blocks({ blocks, words }: { blocks: Block[]; words: Words }) {
  return blocks.map((block, i) => <One key={i} block={block} words={words} />);
}

function One({ block, words }: { block: Block; words: Words }) {
  switch (block.kind) {
    case "heading": {
      const Tag = block.level === 2 ? "h2" : "h3";
      return <Tag id={block.id}><To to={`#${block.id}`}><Text parts={block.text} /></To></Tag>;
    }
    case "text": return <p><Text parts={block.text} /></p>;
    case "code": return <Code block={block} words={words} />;
    case "list": {
      const Tag = block.ordered ? "ol" : "ul";
      return <Tag>{block.items.map((item, i) => <li key={i}><Text parts={item} /></li>)}</Tag>;
    }
    case "table": return (
      <div className="scroll">
        <table>
          <thead><tr>{block.head.map((cell, i) => <th key={i}><Text parts={cell} /></th>)}</tr></thead>
          <tbody>{block.rows.map((row, i) => <tr key={i}>{row.map((cell, j) => <td key={j}><Text parts={cell} /></td>)}</tr>)}</tbody>
        </table>
      </div>
    );
    case "alert": return <Alert kind={block.alert} words={words}><Text parts={block.text} /></Alert>;
    case "picture": return <Shot picture={block} />;
    case "example": return <figure className="example"><div><Shot picture={block.picture} /></div><Code block={block.code} words={words} /></figure>;
    case "cards": return <ul className="cards">{block.items.map((item) => <li key={item.to}><To to={item.to}><span><Shot picture={item.picture} /></span>{item.text}</To></li>)}</ul>;
    case "only": return <div className="only" data-for={block.system}><Blocks blocks={block.blocks} words={words} /></div>;
  }
}

function Shot({ picture: { path, alt, width, height } }: { picture: Picture }) {
  return <img src={PICTURES + path} alt={alt} width={width} height={height} loading="lazy" />;
}

/** Something that the reader must not miss. */
export function Alert({ kind, words, children }: { kind: "note" | "warning"; words: Words; children: ReactNode }) {
  return <div className={`alert ${kind}`}><Icon name={kind} /><div><strong><Say words={words} name={kind} /></strong><p>{children}</p></div></div>;
}

function Code({ block, words }: { block: CodeBlock; words: Words }) {
  return (
    <div className="code">
      {block.name && <div className="bar"><Icon name={block.icon} />{block.name}<Copy text={block.parts.map((part) => (typeof part === "string" ? part : part[1])).join("")} words={words} /></div>}
      <Colored parts={block.parts} />
    </div>
  );
}

export function Colored({ parts }: { parts: Part[] }) {
  return <pre tabIndex={0}><code>{parts.map((part, i) => (typeof part === "string" ? part : <span key={i} className={part[0]}>{part[1]}</span>))}</code></pre>;
}

function Copy({ text, words }: { text: string; words: Words }) {
  const [copied, setCopied] = useState(false);
  useEffect(() => {
    if (!copied) return;
    const timer = setTimeout(() => setCopied(false), 1500);
    return () => clearTimeout(timer);
  }, [copied]);
  const name = copied ? "copied" : "copy";
  return (
    <button className={name} title={plain(words[name])} aria-label={plain(words[name])} onClick={() => navigator.clipboard.writeText(text).then(() => setCopied(true))}>
      <Icon name={name} />
    </button>
  );
}
