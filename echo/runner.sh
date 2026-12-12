#!/bin/bash

[ $# -eq 1 ] || { echo "Error: Exactly 1 argument(interpreter) required" >&2; exit 1; }

INTERPRETER=$1
TEST=test_echo

TMPFILEIN=tmp_file_in
TMPFILEOUT=tmp_file_out

echo "12345" > $TMPFILEIN
cat $TMPFILEIN | $INTERPRETER ./$TEST > $TMPFILEOUT
diff $TMPFILEIN $TMPFILEOUT; [ $? -eq 0 ] || exit 17

cat <<EOF > $TMPFILEIN
A
B
C
EOF
cat $TMPFILEIN | $INTERPRETER ./$TEST > $TMPFILEOUT
diff $TMPFILEIN $TMPFILEOUT; [ $? -eq 0 ] || exit 18

cat <<EOF > $TMPFILEIN
Lorem ipsum dolor sit amet, consectetuer adipiscing elit. Aenean commodo ligula eget dolor. Aenean massa. Cum sociis natoque penatibus et magnis dis parturient montes, nascetur ridiculus mus. Donec quam felis, ultricies nec, pellentesque eu, pretium quis, sem. Nulla consequat massa quis enim. Donec pede justo, fringilla vel, aliquet nec, vulputate eget, arcu. In enim justo, rhoncus ut, imperdiet a, venenatis vitae, justo. Nullam dictum felis eu pede mollis pretium. Integer tincidunt. Cras dapibus. Vivamus elementum semper nisi. Aenean vulputate eleifend tellus. Aenean leo ligula, porttitor eu, consequat vitae, eleifend ac, enim. Aliquam lorem ante, dapibus in, viverra quis, feugiat a, tellus. Phasellus viverra nulla ut metus varius laoreet. Quisque rutrum. Aenean imperdiet. Etiam ultricies nisi vel augue. Curabitur ullamcorper ultricies nisi. Nam eget dui. Etiam rhoncus. Maecenas tempus, tellus eget condimentum rhoncus, sem quam semper libero, sit amet adipiscing sem neque sed ipsum.
EOF
cat $TMPFILEIN | $INTERPRETER ./$TEST > $TMPFILEOUT
diff $TMPFILEIN $TMPFILEOUT; [ $? -eq 0 ] || exit 19
