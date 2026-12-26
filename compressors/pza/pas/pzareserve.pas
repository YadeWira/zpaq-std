{ Out of memory as an exception that can be raised, for libpza on Unix.

  When FreePascal's heap cannot grow it raises EOutOfMemory, and raising
  takes a little heap itself: with none left that fails too, and the runtime
  ends the process, the program that loaded the library with it. Here some
  address space is set aside when a call begins and given back just before
  the exception is raised, so that it can be, and the library's exports turn
  it into PZA_E_MEMORY. (On Windows pzaheap.pas does the same job another
  way.) Nothing happens in a program that never calls ArmReserve. }
unit pzareserve;

{$mode objfpc}{$H+}

interface

{ sets the reserve aside, when it is not }
procedure ArmReserve;

implementation

{$ifdef unix}
uses SysUtils, BaseUnix;

const
  { the heap grows by 256 KiB at a time at most for small blocks, and
    several threads may fail at once }
  RESERVE = 4 * 1024 * 1024;

var
  block: Pointer = nil;
  hooked: LongInt = 0;
  old: TErrorProc = nil;

procedure Failing(errNo: LongInt; address: CodePointer; frame: Pointer);
var p: Pointer;
begin
  if errNo = 203 then begin
    p := InterlockedExchange(block, nil);
    if p <> nil then fpMunmap(p, RESERVE);
  end;
  if old <> nil then old(errNo, address, frame);
end;

procedure ArmReserve;
var p: Pointer;
begin
  if InterlockedExchange(hooked, 1) = 0 then begin
    old := ErrorProc;
    ErrorProc := @Failing;
  end;
  if block <> nil then Exit;
  p := fpMmap(nil, RESERVE, PROT_READ or PROT_WRITE, MAP_PRIVATE or MAP_ANONYMOUS, -1, 0);
  if p = Pointer(-1) then Exit;
  if InterlockedCompareExchange(block, p, nil) <> nil then fpMunmap(p, RESERVE);
end;
{$else}
procedure ArmReserve;
begin
end;
{$endif}

end.
