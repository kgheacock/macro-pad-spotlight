import type * as raycast from "@raycast/api";
import * as macrolight from "@macrolight/api";

export namespace Clipboard {
	export const copy: typeof raycast.Clipboard.copy = (content, opts) => {
		return macrolight.Clipboard.copy(content, {
			concealed: opts?.concealed || opts?.transient,
			...opts,
		});
	};

	export const paste: typeof raycast.Clipboard.paste = macrolight.Clipboard.paste;
	export const read: typeof raycast.Clipboard.read = macrolight.Clipboard.read;
	export const readText: typeof raycast.Clipboard.readText =
		macrolight.Clipboard.readText;
	export const clear: typeof raycast.Clipboard.clear = macrolight.Clipboard.clear;
}
