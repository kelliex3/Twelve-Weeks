"""codesig.py - hash of a Python module's CODE, not its text: comments, docstrings and blank lines do not count.

The level edit stamps (level_edit._digest_parts) and the morph stamps (level_morph._digest) keyed the raw file bytes of their code
modules, so a comment edit in level_edit.py made all 29 edited levels of every map stale (204k: the map step re-ran everything).
code_sig(path) = sha1 of ast.dump() of the module with every docstring removed; any real code change still changes it."""
import ast
import hashlib
import os

_memo = {}


def _strip_docstrings(tree):
    for node in ast.walk(tree):
        if isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
            b = node.body
            if b and isinstance(b[0], ast.Expr) and isinstance(getattr(b[0], "value", None), ast.Constant) and isinstance(b[0].value.value, str):
                node.body = b[1:] or [ast.Pass()]
    return tree


def code_sig(path, n=10):
    st = os.stat(path)
    k = (os.path.abspath(path), st.st_size, st.st_mtime_ns)
    if k not in _memo:
        src = open(path, "rb").read()
        try:
            dump = ast.dump(_strip_docstrings(ast.parse(src)), annotate_fields=False, include_attributes=False)
            _memo[k] = hashlib.sha1(b"ast1:" + dump.encode()).hexdigest()
        except SyntaxError:
            _memo[k] = hashlib.sha1(src).hexdigest()
    return _memo[k][:n]
