import type { ReactNode } from "react";

/** A window as our apps have it. */
export function Window({ title, className = "", children }: { title: ReactNode; className?: string; children: ReactNode }) {
  return (
    <section className={`win ${className}`}>
      <Bar><h2>{title}</h2></Bar>
      {children}
    </section>
  );
}

export function Bar({ children }: { children: ReactNode }) {
  return <header>{children}<span className="ctl" aria-hidden="true"><i /><i /><i /></span></header>;
}
