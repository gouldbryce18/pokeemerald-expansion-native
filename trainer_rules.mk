# party files are run through trainerproc, which is a tool that converts party data to an output file
# matching the current trainer .h formatting

AUTO_GEN_TARGETS += src/data/trainers.h
AUTO_GEN_TARGETS += src/data/trainers_frlg.h
AUTO_GEN_TARGETS += src/data/battle_partners.h
AUTO_GEN_TARGETS += test/battle/trainer_control.h
AUTO_GEN_TARGETS += test/battle/partner_control.h
AUTO_GEN_TARGETS += src/data/debug_trainers.h
AUTO_GEN_TARGETS += src/data/trainers_johto.h
AUTO_GEN_TARGETS += src/data/trainers_kanto.h

%.h: %.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@ -i $< -

# Pokémon Universe: Johto's own table (gJohtoTrainers, src/data.c) is indexed from 0, while
# its trainer ids start at JOHTO_TRAINERS_START: each entry's index is made relative to it.
# Pokémon Universe: Kanto's own table (gKantoTrainers) in the Emerald build, from FRLG's party
# file, where FRLG's trainer names are Kanto's ids (constants/opponents_kanto.h).
src/data/trainers_kanto.h: src/data/trainers_frlg.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@.tmp -i $< -
	sed -E -e 's/^( *\[DIFFICULTY_[A-Z]+\]\[)TRAINER_NONE\] =/\10] = \/\/ FRLG'"'"'s TRAINER_NONE: slot 0, no Kanto id/' \
	       -e 's/^( *\[DIFFICULTY_[A-Z]+\]\[)(TRAINER_[A-Z0-9_]+)\] =/\1\2 - KANTO_TRAINERS_START] =/' $@.tmp > $@
	rm -f $@.tmp

src/data/trainers_johto.h: src/data/trainers_johto.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@.tmp -i $< -
	sed -E 's/^( *\[DIFFICULTY_[A-Z]+\]\[)(TRAINER_[A-Z0-9_]+)\] =/\1\2 - JOHTO_TRAINERS_START] =/' $@.tmp > $@
	rm -f $@.tmp
