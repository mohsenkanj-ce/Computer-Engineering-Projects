library IEEE;
use IEEE.std_logic_1164.ALL;

library work;
use work.my_types.ALL;
use work.my_components.ALL;

entity mips_cpu is
--	port(
--		Clk: in std_logic
--	);
end mips_cpu;

architecture mips_cpu_arch of mips_cpu is

	signal Clk: std_logic;
	
	signal pc_input, pc_output: std_logic_vector(31 downto 0);
	signal instruction: std_logic_vector(31 downto 0);
	signal branch_mux_input: std_logic_2d_2_32;
	signal pc_branch_and_zero, branch, ALU_zero: std_logic;
	
	signal RegDst, ALUSrc, MemToReg, RegWrite, MemWrite: std_logic;
	signal ALUOp: std_logic_vector(1 downto 0);
	
	signal RegDst_mux_input: std_logic_2d_2_5;
	signal Dest_reg_address: std_logic_vector(4 downto 0);
	
	signal read_reg1, read_reg2: std_logic_vector(31 downto 0);
	
	signal sign_extend_result: std_logic_vector(31 downto 0);
	
	signal ALUSrc_mux_input: std_logic_2d_2_32;
	signal ALUSrc_mux_out: std_logic_vector(31 downto 0);
	signal ALUControl: std_logic_vector( 3 downto 0);
	
	signal ALUResult: std_logic_vector(31 downto 0);
	signal ALUOverflow, Zero: std_logic;
	
	signal data_memory_out_clk: std_logic;
	
	signal MemToReg_mux_input: std_logic_2d_2_32;
	signal MemToReg_mux_output: std_logic_vector(31 downto 0);
	
	
begin
	
	Clk_process: process
	begin
		Clk <= '0';
		wait for 5 ns;
		Clk <= '1';
		wait for 5 ns;
	end process;
	
	pc_register: n_register port map(
		D => pc_input,
		Clk => Clk,
		En =>'1',
		Q => pc_output
	);
	
	instruction_mem: instruction_memory port map(
		address => pc_output(15 downto 0),
		data => "00000000000000000000000000000000",
		clock => Clk,
		wren => '0',
		q => instruction
	);
	
	pc_adder: nbit_add_sub port map(
		A => pc_output,
      B =>"00000000000000000000000000000001",
		CarryIn => '0',
		Add_Sub => '0',
      Sum => branch_mux_input(0)
	);
	
	immediate_adder: nbit_add_sub port map(
		A => branch_mux_input(0),
      B => sign_extend_result,
		CarryIn => '0',
		Add_Sub => '0',
      Sum => branch_mux_input(1)
	);
	
	pc_branch_and_zero <= branch and ALU_zero;
	
	branch_mux: mux_2to1 port map(
		sel => pc_branch_and_zero, 
      data => branch_mux_input,
      result => pc_input
	);
	
	control_unt: control_unit port map(
		Op => instruction(31 downto 26),
      RegDst => RegDst,
		ALUSrc => ALUSrc,
		MemToReg => MemToReg,
		RegWrite => RegWrite,
		MemWrite => MemWrite,
		Branch => Branch,
		ALUOp1 => ALUOp(1),
		ALUOp0 => ALUOp(0)
	);
	
	RegDst_mux_input(0) <= instruction(20 downto 16);
	RegDst_mux_input(1) <= instruction(15 downto 11);
	
	RegDst_mux: mux_2to1_5bits port map( 
        sel => RegDst,
        data => RegDst_mux_input,
        result => Dest_reg_address
   );
	
	regist_file: register_file port map(
		RegWr => RegWrite,
		Rw => Dest_reg_address,
		Ra => instruction(25 downto 21),
		Rb => instruction(20 downto 16),
		Clk => Clk,
		busW => MemToReg_mux_output,
		busA => read_reg1,
		busB => read_reg2
	);
	
	sgn_extnd: sign_extend port map( 
	immediate16 => instruction(15 downto 0), 
	immediate32 => sign_extend_result
	);
	
	ALUSrc_mux_input(0) <= read_reg2;
	ALUSrc_mux_input(1) <= sign_extend_result;
	
	ALUSrc_mux: mux_2to1 port map(
		sel => ALUSrc, 
      data => ALUSrc_mux_input,
      result => ALUSrc_mux_out
	);
	
	ALU_contrl: ALU_control_unit port map( 
		funct => instruction(5 downto 0),
		ALUOp => ALUOp,
      Operation => ALUControl
	);
	
	ALU_unit: ALU_32bit port map(
		a => read_reg1,
		b => ALUSrc_mux_out,
		ALUControl => ALUControl,
		Result => ALUResult,
		overflow => ALUOverflow,
		zero => Zero
	);
	
	data_memory_out_clk <= Clk after 2 ns;
	
	data_mem: data_memory port map
	(
		address => ALUResult(15 downto 0),
		clock => Clk,
		outclock => data_memory_out_clk,
		data  => read_reg2,
		wren  => MemWrite,
		q => MemToReg_mux_input(1)
	);
	
	MemToReg_mux_input(0) <= ALUResult;
	
	MemToReg_mux: mux_2to1 port map(
		sel => MemToReg, 
      data => MemToReg_mux_input,
      result => MemToReg_mux_output
	);
	
	
	
end mips_cpu_arch;

