# party files are run through trainerproc, which is a tool that converts party data to an output file
# matching the current trainer .h formatting

AUTO_GEN_TARGETS += src/data/trainers.h
AUTO_GEN_TARGETS += src/data/trainers_frlg.h
AUTO_GEN_TARGETS += src/data/battle_partners.h
AUTO_GEN_TARGETS += test/battle/trainer_control.h
AUTO_GEN_TARGETS += test/battle/partner_control.h
AUTO_GEN_TARGETS += src/data/debug_trainers.h
AUTO_GEN_TARGETS += src/data/trainers_johto.h

%.h: %.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@ -i $< -

# Pokémon Universe: Johto's own table (gJohtoTrainers, src/data.c) is indexed from 0, while
# its trainer ids start at JOHTO_TRAINERS_START: each entry's index is made relative to it.
src/data/trainers_johto.h: src/data/trainers_johto.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@.tmp -i $< -
	sed -E 's/^( *\[DIFFICULTY_[A-Z]+\]\[)(TRAINER_[A-Z0-9_]+)\] =/\1\2 - JOHTO_TRAINERS_START] =/' $@.tmp > $@
	rm -f $@.tmp
