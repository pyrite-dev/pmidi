#include <TurboSynth/MIDI.h>
#include <emscripten.h>

EM_JS(void, js_note_callback, (int id, int channel, int key, int velocity), {
	var fn = (Module.__callbacks || {})[id];
	if(fn) fn({
		type : "note",
		channel : channel,
		key : key,
		velocity : velocity
	});
});

EM_JS(void, js_programChange_callback, (int id, int channel, int program), {
	var fn = (Module.__callbacks || {})[id];
	if(fn) fn({
		type : "programChange",
		channel : channel,
		program : program
	});
});

void WASMInterface_Parse(int id, unsigned char* midi) {
	MidiEvent ev;

	MidiStream_Parse(NULL, &midi, NULL, &ev);
	switch(ev.type) {
	case MidiEventNote:
		js_note_callback(id, ev.note.channel, ev.note.key, ev.note.velocity);
		return;
	case MidiEventProgramChange:
		js_programChange_callback(id, ev.programChange.channel, ev.programChange.program);
		return;
	}
}
